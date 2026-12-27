#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <map>

struct Command{
    std::string tableName;
    std::string type;
    bool isValid = false;

    std::string conditionField;
    std::string conditionValue;

    std::map<std::string, std::string> fields;  // Fields and values for INSERT/UPDATE.
};

#endif