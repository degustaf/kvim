#include "buffer.hpp"

#include <cstring>
#include <fstream>
#include <string>

Buffer::Buffer() : _rows() {}

Buffer::Buffer(const char *filename) {
  auto f = std::ifstream(filename);
  std::string line;
  while (std::getline(f, line)) {
    _rows.push_back(line);
  }
}

std::string Buffer::getLineContent(int n) const {
  if (n < (int)_rows.size()) {
    return _rows[(size_t)n];
  }
  return "";
}

int Buffer::rowLength(int n) const {
  if (0 <= n && n < (int)_rows.size()) {
    return (int)_rows[(size_t)n].size();
  }
  return 0;
}
