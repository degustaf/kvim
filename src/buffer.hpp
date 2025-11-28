#pragma once

#include <string>
#include <vector>

struct Buffer {
  Buffer();
  Buffer(const char *filename);

  int rows() const { return (int)_rows.size(); };
  std::string getLineContent(int n) const;
  int rowLength(int n) const;
  int rowCxtoRx(int n, int cx) const;

private:
  std::vector<std::string> _rows;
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
