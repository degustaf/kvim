#pragma once

#include <memory>
#include <string>
#include <vector>

struct Buffer {
  Buffer();

  int rows() const { return numrows; };
  std::string getLineContent(int n) const;

private:
  struct erow {
    int size;
    char *chars;
  };

  int numrows;
  erow row;
};

/*
 * This is the general outline of structures needed for a piece tree. It's
public interface should mimic the Buffer struct above, and should eventually
replace it. The actual tree structure should be a Red-Black Tree.

https://code.visualstudio.com/blogs/2018/03/23/text-buffer-reimplementation

struct PieceTree {
  int rows() const;
  std::string getLineContent(int n) const;

private:
  struct Buffer {
    std::string value;
    std::vector<int> lineStarts;
  };
  struct BufferPosition {
    int index;
    int remainder;
  };
  struct Node {
    int bufferIndex;
    BufferPosition start;
    BufferPosition end;

    int leftLength;
    int rightLength;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    Node *parent;
  };

  std::vector<Buffer> buffers;
  Node root;
};
*/
