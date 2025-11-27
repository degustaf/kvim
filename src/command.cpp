#include "command.hpp"

#include <algorithm>
#include <cstdlib>
#include <ncurses.h>

void MoveCommand::execute(EditorState &e) {
  e.curX = std::clamp(e.curX + dx, 0, getmaxx(e.w) - 1);
  e.curY = std::clamp(e.curY + dy, 0, e.b.rows() - 1);
}

void MoveRowCommand::execute(EditorState &e) {
  if (y < 0) {
    e.curY = e.b.rows() + y;
  } else {
    e.curY = y;
  }
}

void ExitCommand::execute(EditorState &) {
  endwin();
  exit(0);
}

void CharCommand::execute(EditorState &e) { waddch(e.w, c); }
