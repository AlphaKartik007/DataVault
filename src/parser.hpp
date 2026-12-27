#ifndef PARSER_HPP
#define PARSER_HPP

#include "command.hpp"

#include <string>
#include <vector>
#include <map>
#include <cstddef>

std::vector<std::string> generateTokens(std::string &input);
std::string toUpper(std::string token);
bool parseFields(const std::vector<std::string> &tokens,
                 size_t from, std::map<std::string, 
                 std::string> &record);

// Validate command syntax and extract its required information.
Command parseCommand(const std::vector<std::string> &tokens);

#endif