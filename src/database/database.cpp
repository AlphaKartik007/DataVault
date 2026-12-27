#include "database.hpp"
#include "../table/table.hpp"

#include <iostream>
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
    table.buildIndex("name");   // Create the default index for name-based searches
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
        return nullptr;

    return &(it->second);
}

bool Database::saveAll(const string& directory) const{
    // Ensure the directory exists before saving table files.
    filesystem::create_directories(directory);
    for(const auto& table : tables){
        string path = directory + "/" + table.first + ".db";
        if(!table.second.saveTable(path))
            return false;
    }
    return true;
}

bool Database::loadAll(const string& directory){
    if(!filesystem::exists(directory)){
        return true;
    }

    // Clear existing tables before loading saved ones to avoid duplicate or stale data.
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
            table.buildIndex("name");   // Rebuild the index after loading the records
            tables.emplace(filename, std::move(table));
        }
    }
    return true;
}
