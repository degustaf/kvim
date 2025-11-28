#pragma once

#include <ncurses.h>

#include "state.hpp"

struct Command {
  virtual void execute(EditorState &) = 0;
  // virtual void undo(WINDOW *w) = 0;
  virtual ~Command() = default;
};

struct MoveCommand : Command {
  MoveCommand(int dy, int dx) : dy(dy), dx(dx){};
  virtual void execute(EditorState &) override;
  virtual ~MoveCommand() = default;
  int dy;
  int dx;
};

struct MoveColCommand : Command {
  MoveColCommand(int x) : x(x){};
  virtual void execute(EditorState &) override;
  virtual ~MoveColCommand() = default;
  int x;
};

struct MoveRowCommand : Command {
  MoveRowCommand(int y) : y(y){};
  virtual void execute(EditorState &) override;
  virtual ~MoveRowCommand() = default;
  int y;
};

struct MovePageCommand : Command {
  MovePageCommand(int y) : y(y){};
  virtual void execute(EditorState &) override;
  virtual ~MovePageCommand() = default;
  int y;
};

struct ExitCommand : Command {
  virtual void execute(EditorState &) override;
  virtual ~ExitCommand() = default;
};

struct CharCommand : Command {
  CharCommand(chtype c) : c(c){};
  virtual void execute(EditorState &) override;
  virtual ~CharCommand() = default;
  chtype c;
};
