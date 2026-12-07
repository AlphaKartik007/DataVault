#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <map>

struct Command{
    std::string type;
    bool isValid = false;

    std::string conditionField;
    std::string conditionValue;

    std::string updateField;
    std::string updateValue;

    std::map<std::string, std::string> fields;
};

#endif