#include <ncurses.h>

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <memory>

#include "buffer.hpp"
#include "command.hpp"

#define KVIM_VERSION_MAJOR 0
#define KVIM_VERSION_MINOR 0
#define KVIM_VERSION_PATCH 1

static void editorDrawRows(WINDOW *w, Buffer &b) {
  // Cache current cursor position.
  int x = getcurx(w);
  int y = getcury(w);

  int maxY = getmaxy(w);
  for (int y = 0; y <= maxY; y++)
    mvwaddch(w, y, 0, '~');

  if (b.rows() == 0) {
    int maxX = getmaxx(w);
    static const char *verStr = "Kvim editor -- version %d.%d.%d";
    static const int len = snprintf(nullptr, 0, verStr, KVIM_VERSION_MAJOR,
                                    KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
    mvwprintw(w, maxY / 3, (maxX - len) / 2, verStr, KVIM_VERSION_MAJOR,
              KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
  } else {

    int lastRow = std::min(b.rows(), maxY);
    for (int y = 0; y < lastRow; y++) {
      auto str = b.getLineContent(y);
      mvwprintw(w, y, 2, "%s", str.c_str());
    }
  }

  // Restore original cursor position.
  wmove(w, y, x);
}

static void editorRefreshScreen(WINDOW *w, Buffer &b) {
  editorDrawRows(w, b);
  wrefresh(w);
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
    // TODO
    return nullptr;
  case KEY_PPAGE:
    // TODO
    return nullptr;
  case KEY_HOME:
    return std::make_unique<MoveRowCommand>(0);
  case KEY_END:
    return std::make_unique<MoveRowCommand>(-1);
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
  auto w = stdscr;
  auto buffer = (argc > 1) ? Buffer(argv[1]) : Buffer();

  while (1) {
    editorRefreshScreen(w, buffer);
    auto cmd = editorProcessKeypress(wgetch(w));
    if (cmd) {
      cmd->execute(w);
    }
  }
  endwin();
  return 0;
}
