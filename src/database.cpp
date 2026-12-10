#include "database.hpp"
#include "formatter.hpp"

#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

void Database::displayRecords(const std::vector<std::map<std::string, std::string>> &records)
{
    if (records.empty())
    {
        cout << "No records found.\n";
        return;
    }
    vector<string> columns;
    set<string> seen;

    for (const auto &record : records)
    {
        for (const auto &rec : record)
        {
            if (seen.find(rec.first) == seen.end())
            {
                columns.push_back(rec.first);
                seen.insert(rec.first);
            }
        }
    }

    vector<size_t> widths;
    for (const string &col : columns)
    {
        size_t w = col.size();
        for (const auto &rec : records)
        {
            auto it = rec.find(col);
            if (it != rec.end())
            {
                w = max(w, it->second.size());
            }
        }
        widths.push_back(max<std::size_t>(w, 1));
    }

    printBorder(widths);
    printRow(columns, widths);
    printBorder(widths);
    for (const auto &record : records)
    {
        vector<string> cells;
        for (const string &col : columns)
        {
            auto it = record.find(col);
            cells.push_back(it != record.end() ? it->second : "-");
        }
        printRow(cells, widths);
    }
    printBorder(widths);
    cout << records.size() << " records\n";
}

void Database::insertRecord(map<string, string> record)
{
    table.push_back(record);
    cout << "Record inserted successfully.\n";
}

void Database::selectAll()
{
    displayRecords(table);
}

void Database::selectWhere(const std::string &field, const std::string &value)
{
    std::vector<std::map<std::string, std::string>> matchingRecords;

    for (const auto &record : table)
    {
        auto it = record.find(field);
        if (it != record.end() && it->second == value)
        {
            matchingRecords.push_back(record);
        }
    }
    displayRecords(matchingRecords);
}

void Database::updateWhere(const std::string &field,
                           const std::string &value,
                           const std::map<std::string, std::string> &updates)
{
    int updatedCount = 0;
    for (auto &record : table)
    {
        auto it = record.find(field);
        if (it != record.end() && it->second == value)
        {
            for (auto &update : updates)
            {
                record[update.first] = update.second;
                updatedCount++;
            }
        }
    }

    if (updatedCount == 0)
    {
        cout << "No matching records found.\n";
    }
    else
    {
        cout << updatedCount << " record(s) updated successfully.\n";
    }
}

void Database::deleteWhere(const std::string &field, const std::string &value)
{
    int deletedRecords = 0;
    for (auto it = table.begin(); it != table.end();)
    {
        const auto &currRecord = *it;
        auto fieldIt = currRecord.find(field);
        if (fieldIt != currRecord.end() && fieldIt->second == value)
        {
            it = table.erase(it);
            deletedRecords++;
        }
        else
        {
            it++;
        }
    }
    if (deletedRecords == 0)
    {
        cout << "No matching records found.\n";
    }
    else
    {
        cout << deletedRecords << " record(s) deleted successfully.\n";
    }
}

bool Database::saveTable(const string &path) const
{
    ofstream file;
    file.open(path);
    if (!file.is_open())
    {
        cout<<"Error opening the file.\n";
        return false;
    }
    for (const auto &records : table)
    {
        bool firstField = true;
        for (const auto &record : records)
        {
            if(!firstField){
                file<<";";
            }
            file << record.first << "=" << record.second;
            firstField = false;
        }
        file << "\n";
    }
    bool success = file.good();
    file.close();
    return success;
}

bool Database::loadTable(const std::string& path){
    ifstream file;
    file.open(path);
    if(!file.is_open()){
        cout<<"Error loading the saved file.\n";
        return false;
    }

    table.clear();

    string line;

    while(getline(file, line)){
        if(line.empty())continue;

        map<string, string> record;
        stringstream ss(line);
        string token;
        while(getline(ss, token, ';')){
            auto it = token.find('=');
            if(it == string::npos)continue;
            string key = token.substr(0, it);
            string value = token.substr(it+1);
            if(key.empty() || value.empty())continue;
            record[key] = value;
        }
        if(!record.empty()){
            table.push_back(record);
        }
    }
    return !file.bad(); 
}