#include "command.hpp"

#include <algorithm>
#include <cstdlib>
#include <ncurses.h>

void MoveCommand::execute(EditorState &e) {
  if (e.b.rows() > 0) {
    e.curY = std::clamp(e.curY + dy, 0, e.b.rows() - 1);
    e.curX = std::clamp(e.curX + dx, 0, e.b.rowLength(e.curY));
  }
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
