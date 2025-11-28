#include <ncurses.h>

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <memory>

#include "buffer.hpp"
#include "command.hpp"
#include "state.hpp"

#define KVIM_VERSION_MAJOR 0
#define KVIM_VERSION_MINOR 0
#define KVIM_VERSION_PATCH 1

static void editorDrawRows(EditorState &state) {
  auto w = state.w;

  int maxY = getmaxy(w);
  int maxX = getmaxx(w);
  for (int y = 0; y <= maxY; y++)
    mvwaddch(w, y, 0, '~');

  if (state.b.rows() == 0) {
    int maxX = getmaxx(w);
    static const char *verStr = "Kvim editor -- version %d.%d.%d";
    static const int len = snprintf(nullptr, 0, verStr, KVIM_VERSION_MAJOR,
                                    KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
    mvwprintw(w, maxY / 3, (maxX - len) / 2, verStr, KVIM_VERSION_MAJOR,
              KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
  } else {
    for (int y = 0; y < maxY; y++) {
      auto str = state.b.getLineContent(state.rowOffset + y);
      int len = (int)str.size() - state.colOffset;
      len = std::clamp(len, 0, maxX);
      if (len > 0) {
        mvwprintw(w, y, 2, "%s",
                  str.substr((size_t)state.colOffset, (size_t)len).c_str());
      }
    }
  }

  // +2 is for the "~ " at the beginning of the row.
  wmove(w, state.curY - state.rowOffset, state.renderX - state.colOffset + 2);
}

static void editorRefreshScreen(EditorState &state) {
  state.editorScroll();
  werase(state.w);
  // wclear(state.w);
  editorDrawRows(state);
  wrefresh(state.w);
}

static std::unique_ptr<Command> editorProcessKeypress(int c) {
  switch (c) {
  case KEY_LEFT:
    return std::make_unique<MoveCommand>(0, -1);
  case KEY_RIGHT:
    return std::make_unique<MoveCommand>(0, 1);
  case KEY_UP:
    return std::make_unique<MoveCommand>(-1, 0);
  case KEY_DOWN:
    return std::make_unique<MoveCommand>(1, 0);
  case KEY_NPAGE:
    return std::make_unique<MovePageCommand>(1);
  case KEY_PPAGE:
    return std::make_unique<MovePageCommand>(-1);
  case KEY_HOME:
    return std::make_unique<MoveColCommand>(0);
  case KEY_END:
    return std::make_unique<MoveColCommand>(-1);
  case KEY_DC:
    // TODO
    return nullptr;
  default: {
    assert(c >= 0);
    const char *ptr = unctrl((chtype)c);
    if (strlen(ptr) == 0)
      break;

    switch (ptr[0]) {
    case '^':
      if (strlen(ptr) == 2 && ptr[1] == 'Q') {
        return std::make_unique<ExitCommand>();
      }
      return std::make_unique<CharCommand>(c);

    default:
      return std::make_unique<CharCommand>(c);
    }
    break;
  }
  }
  assert(false);
}

int main(int argc, char **argv) {
  initscr();
  raw(); // disable line buffering and catch control commands, like ctrl-C.
  // cbreak(); // disable line buffering, but let control commands reach the OS.
  nonl(); // Do not convert ^M to newline.
  noecho();
  keypad(stdscr, true); // Let getch catch function keys and arrows.
  auto state = (argc > 1) ? EditorState(argv[1]) : EditorState();

  while (1) {
    editorRefreshScreen(state);
    auto cmd = editorProcessKeypress(wgetch(state.w));
    if (cmd) {
      cmd->execute(state);
    }
  }
  endwin();
  return 0;
}
