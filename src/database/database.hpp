#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "../table/table.hpp"

#include <map>

class Database
{
    private:
    std::map<std::string, Table> tables;
    std::string activeTable;

    public:
    bool createTable(const std::string& tableName);
    bool useTable(const std::string& tableName);
    Table* getActiveTable();
};

#endif