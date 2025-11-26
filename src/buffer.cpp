#include "buffer.hpp"

#include <cstring>

Buffer::Buffer() {
  const char *line = "Hello, world!";
  int size = (int)strlen(line);

  numrows = 1;
  row.size = size;
  row.chars = strdup(line);
}

std::string Buffer::getLineContent(int n) const {
  if (n < numrows) {
    return std::string(row.chars, row.chars + row.size);
  }
  return "";
}
