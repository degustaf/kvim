#include "command.hpp"

#include <algorithm>
#include <cstdlib>
#include <ncurses.h>

void MoveCommand::execute(EditorState &e) {
  auto rows = e.b.rows();
  if (rows > 0) {
    e.curY = std::clamp(e.curY + dy, 0, rows - 1);

    e.curX += dx;
    while (e.curX < 0 && e.curY > 0) {
      e.curY--;
      e.curX += e.b.rowLength(e.curY);
    }
    if (e.curX < 0)
      e.curX = 0;

    while (e.curX >= e.b.rowLength(e.curY) && e.curY < rows - 1) {
      e.curX -= e.b.rowLength(e.curY);
      e.curY++;
    }
    if (e.curX >= e.b.rowLength(e.curY))
      e.curX = e.b.rowLength(e.curY) - 1;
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
