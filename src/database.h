#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <vector>
#include <map>
#include <string>

class Database
{
    private:
    std::vector<std::map<std::string, std::string>> table;

    public:
    void insertRecord(std::map<std::string, std::string> record);
    void selectAll();
};

#endif