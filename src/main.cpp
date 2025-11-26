#include <ncurses.h>

#include <cassert>
#include <cstdlib>
#include <cstring>
#include <iostream>

#define KVIM_VERSION_MAJOR 0
#define KVIM_VERSION_MINOR 0
#define KVIM_VERSION_PATCH 1

static void editorDrawRows(WINDOW *w) {
  // Cache current cursor position.
  int x = getcurx(w);
  int y = getcury(w);

  int maxY = getmaxy(w);
  for (int y = 0; y <= maxY; y++)
    mvwaddch(w, y, 0, '~');

  int maxX = getmaxx(w);
  static const char *verStr = "Kvim editor -- version %d.%d.%d";
  static const int len = snprintf(nullptr, 0, verStr, KVIM_VERSION_MAJOR,
                                  KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
  mvwprintw(w, maxY / 3, (maxX - len) / 2, verStr, KVIM_VERSION_MAJOR,
            KVIM_VERSION_MINOR, KVIM_VERSION_PATCH);
  // Restore original cursor position.
  wmove(w, y, x);
}

static void editorRefreshScreen(WINDOW *w) {
  editorDrawRows(w);
  wrefresh(w);
}

static void editorProcessKeypress(WINDOW *w) {
  int c = wgetch(w);
  int x = getcurx(w);
  int y = getcury(w);
  switch (c) {
  case KEY_LEFT:
    wmove(w, y, x - 1);
    break;
  case KEY_RIGHT:
    wmove(w, y, x + 1);
    break;
  case KEY_UP:
    wmove(w, y - 1, x);
    break;
  case KEY_DOWN:
    wmove(w, y + 1, x);
    break;
  case KEY_NPAGE:
    // TODO
    break;
  case KEY_PPAGE:
    // TODO
    break;
  case KEY_HOME:
    wmove(w, 0, x);
    break;
  case KEY_END:
    wmove(w, getmaxy(w) - 1, x);
    break;
  case KEY_DC:
    // TODO
    // break;
  default: {
    assert(c >= 0);
    const char *ptr = unctrl((chtype)c);
    if (strlen(ptr) == 0)
      break;

    switch (ptr[0]) {
    case '^':
      if (strlen(ptr) == 2 && ptr[1] == 'Q') {
        endwin();
        std::cerr << c << "\n";
        exit(0);
      }
      waddch(w, (chtype)c);
      break;

    default:
      waddch(w, (chtype)c);
    }
    break;
  }
  }
}

int main(void) {
  initscr();
  raw(); // disable line buffering and catch control commands, like ctrl-C.
  // cbreak(); // disable line buffering, but let control commands reach the OS.
  nonl(); // Do not convert ^M to newline.
  noecho();
  keypad(stdscr, true); // Let getch catch unction keys and arrows.
  auto w = stdscr;

  while (1) {
    editorRefreshScreen(w);
    editorProcessKeypress(w);
  }
  endwin();
  return 0;
}
