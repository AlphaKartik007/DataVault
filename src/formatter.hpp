#ifndef FORMATTER_HPP
#define FORMATTER_HPP

#include <vector>
#include <string>
#include <cstddef>

void printBorder(const std::vector<size_t> &widths);
void printRow(const std::vector<std::string> &cells,
              const std::vector<size_t> &widths);

#endif