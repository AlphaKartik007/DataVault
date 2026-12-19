#include "database.hpp"

#include <iostream>

using namespace std;

bool Database::createTable(const string &tableName)
{
    if (tables.find(tableName) != tables.end())
    {
        cout << tableName << " already exists, can't create a new table with same name.\n";
        return false;
    }
    cout << "Table " << tableName << " created successfully.\n";
    tables.emplace(tableName, Table{});
    return true;
}

bool Database::useTable(const std::string &tableName)
{
    auto it = tables.find(tableName);
    if (it == tables.end())
    {
        cout << tableName << " does not exist!\n";
        return false;
    }
    activeTable = tableName;
    cout << "Using table " << tableName << "\n";
    return true;
}

Table *Database::getActiveTable()
{
    auto it = tables.find(activeTable);
    if (it == tables.end())
    {
        cerr << "No active table selected.\n";
        return nullptr;
    }

    return &(it->second);
}