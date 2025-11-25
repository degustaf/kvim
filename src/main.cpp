#include <ncurses.h>

#include <cstdlib>
#include <cstring>

static void editorDrawRows(WINDOW *w) {
  int maxY = getmaxy(w);
  for (int y = 0; y < maxY; y++)
    mvwaddch(w, y, 0, '~');
}

static void editorRefreshScreen(WINDOW *w) {
  editorDrawRows(w);
  wrefresh(w);
}

static void editorProcessKeypress(WINDOW *w) {
  chtype c = (chtype)wgetch(w);
  const char *ptr = unctrl(c);
  if (strlen(ptr) == 0)
    return;

  switch (ptr[0]) {
  case '^':
    if (strlen(ptr) == 2 && ptr[1] == 'Q') {
      endwin();
      exit(0);
    }
    waddch(w, c);
    break;

  default:
    waddch(w, c);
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
