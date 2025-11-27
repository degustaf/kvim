#pragma once

#include <ncurses.h>

#include "buffer.hpp"

struct EditorState {
  EditorState() : w(stdscr), b(){};
  EditorState(const char *filename) : w(stdscr), b(filename){};

  void editorScroll(void) {
    if (curY < rowOffset) {
      rowOffset = curY;
    } else if (curY >= rowOffset + getmaxy(w)) {
      rowOffset = curY - getmaxy(w) + 1;
    }
    if (curX < colOffset) {
      colOffset = curX;
    } else if (curX >= colOffset + getmaxx(w)) {
      colOffset = curX - getmaxx(w) + 1;
    }
  }

  WINDOW *w;
  Buffer b;
  int curY = 0;
  int curX = 0;
  int rowOffset = 0;
  int colOffset = 0;
};
