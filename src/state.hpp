#pragma once

#include <ncurses.h>

#include "buffer.hpp"

struct EditorState {
  EditorState() : w(stdscr), b(){};
  EditorState(const char *filename) : w(stdscr), b(filename){};

  void editorScroll(void) {
    renderX = (curY < b.rows()) ? b.rowCxtoRx(curY, curX) : 0;

    if (curY < rowOffset) {
      rowOffset = curY;
    } else if (curY >= rowOffset + getmaxy(w)) {
      rowOffset = curY - getmaxy(w) + 1;
    }
    if (renderX < colOffset) {
      colOffset = renderX;
    } else if (renderX >= colOffset + getmaxx(w)) {
      colOffset = renderX - getmaxx(w) + 1;
    }
  }

  WINDOW *w;
  Buffer b;
  int curY = 0;
  int curX = 0;
  int renderX = 0;
  int rowOffset = 0;
  int colOffset = 0;
};
