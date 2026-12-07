#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <map>

std::vector<std::string> generateTokens(std::string &input);
std::string toUpper(std::string token);
bool parseFields(std::vector<std::string> &tokens,
                 size_t from, std::map<std::string, 
                 std::string> &record);

#endif