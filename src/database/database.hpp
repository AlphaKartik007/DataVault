#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "../table/table.hpp"

#include <map>

class Database
{
    private:
    std::map<std::string, Table> tables;   // Stores all tables using their names as keys.
    std::string activeTable;            // Name of the currently selected table.

    public:
    bool createTable(const std::string& tableName);
    bool useTable(const std::string& tableName);
    Table* getActiveTable();
    bool saveAll(const std::string& directory) const;
    bool loadAll(const std::string& directory);
};

#endif