#include "database.hpp"
#include "../table/table.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>

using namespace std;

bool Database::createTable(const string &tableName)
{
    if (tables.find(tableName) != tables.end())
    {
        cout << tableName << " already exists, can't create a new table with same name.\n";
        return false;
    }
    Table table;
    table.buildIndex("name");
    tables.emplace(tableName, std::move(table));
    cout << "Table " << tableName << " created successfully.\n";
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

bool Database::saveAll(const string& directory) const{
    filesystem::create_directories(directory);
    for(const auto& table : tables){
        string filename = table.first;
        string path = directory + "/" + filename + ".db";
        if(!table.second.saveTable(path))
            return false;
    }
    return true;
}

bool Database::loadAll(const string& directory){
    if(!filesystem::exists(directory)){
        return true;
    }

    tables.clear();
    activeTable.clear();

    for(const auto& entry : filesystem::directory_iterator(directory)){
        if(entry.is_regular_file() && entry.path().extension() == ".db"){
            string filename = entry.path().stem().string();
            Table table;
            if(!table.loadTable(entry.path().string())){
                cerr<<"Failed to load table.\n";
                return false;
            }
            table.buildIndex("name");
            tables.emplace(filename, std::move(table));
        }
    }
    return true;
}
