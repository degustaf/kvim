#include "buffer.hpp"

#include <cassert>
#include <cstddef>
#include <cstring>
#include <fstream>
#include <string>

#define TAB_STOP 8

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
    size_t tabs = 0;
    auto &str = _rows[(size_t)n];
    for (auto c : str) {
      if (c == '\t')
        tabs++;
    }
    auto ret = std::string();
    ret.reserve(str.size() + (TAB_STOP - 1) * tabs);
    auto idx = 0;
    for (auto c : str) {
      if (c == '\t') {
        ret.push_back(' ');
        idx++;
        while (idx % TAB_STOP != 0) {
          ret.push_back(' ');
          idx++;
        }
      } else {
        ret.push_back(c);
        idx++;
      }
    }
    return ret;
  }
  return "";
}

int Buffer::rowLength(int n) const {
  if (0 <= n && n < (int)_rows.size()) {
    return (int)_rows[(size_t)n].size();
  }
  return 0;
}

int Buffer::rowCxtoRx(int n, int cx) const {
  assert((size_t)n < _rows.size());
  auto &str = _rows[(size_t)n];
  assert((size_t)cx < str.size());
  int rx = 0;
  for (int i = 0; i < cx; i++) {
    if (str[(size_t)i] == '\t') {
      rx += TAB_STOP - (rx % TAB_STOP);
    } else {
      rx++;
    }
  }
  return rx;
}
