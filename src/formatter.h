#ifndef FORMATTER_H
#define FORMATTER_H

#include <vector>
#include <string>

void printBorder(const std::vector<size_t> &widths);
void printRow(const std::vector<std::string> &cells,
              const std::vector<size_t> &widths);

#endif