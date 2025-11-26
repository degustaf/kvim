#include "command.hpp"

#include <cstdlib>
#include <ncurses.h>

void MoveCommand::execute(WINDOW *w) {
  int x = getcurx(w);
  int y = getcury(w);
  wmove(w, y + dy, x + dx);
}

void MoveRowCommand::execute(WINDOW *w) {
  if (y < 0) {
    wmove(w, getmaxy(w) + y, getcurx(w));
  } else {
    wmove(w, y, getcurx(w));
  }
}

void ExitCommand::execute(WINDOW *) {
  endwin();
  exit(0);
}

void CharCommand::execute(WINDOW *w) { waddch(w, c); }
