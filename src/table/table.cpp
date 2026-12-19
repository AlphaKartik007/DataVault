#include "table.hpp"
#include "../formatter.hpp"

#include <iostream>
#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

void Table::rebuildIndexes()
{
    for (auto &index : indexes)
    {
        index.second.clear();

        const string &field = index.first;

        for (size_t i = 0; i < records.size(); i++)
        {
            auto it = records[i].find(field);
            if (it != records[i].end())
            {
                index.second[it->second].push_back(static_cast<int>(i));
            }
        }
    }
}


void Table::displayRecords(const vector<map<string, string>> &records)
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
        widths.push_back(max<size_t>(w, 1));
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

void Table::insertRecord(map<string, string> record)
{
    int pos = records.size();

    records.push_back(record);

    for (auto &index : indexes)
    {
        const string &field = index.first;
        auto it = record.find(field);
        if (it != record.end())
        {
            index.second[it->second].push_back(pos);
        }
    }
    cout << "Record inserted successfully.\n";
}

void Table::selectAll()
{
    displayRecords(records);
}

void Table::selectWhere(const string &field, const string &value)
{
    vector<map<string, string>> matchingRecords;

    auto indexIt = indexes.find(field);
    if (indexIt != indexes.end())
    {
        cout << "[Debug] Using index for field: " << field << '\n';
        auto valueIt = indexIt->second.find(value);
        if (valueIt != indexIt->second.end())
        {
            for (int pos : valueIt->second)
            {
                matchingRecords.push_back(records[pos]);
            }
        }
    }
    else
    {
        // Fallback: Linear search
        cout << "[Debug] Using linear scan for field: " << field << '\n';
        for (const auto &record : records)
        {
            auto it = record.find(field);
            if (it != record.end() && it->second == value)
            {
                matchingRecords.push_back(record);
            }
        }
    }

    displayRecords(matchingRecords);
}

void Table::updateWhere(const string &field,
                           const string &value,
                           const map<string, string> &updates)
{
    int updatedCount = 0;

    for (size_t i = 0; i < records.size(); i++)
    {
        auto condition = records[i].find(field);

        if (condition != records[i].end() && condition->second == value)
        {
            for (const auto &update : updates)
            {
                const string &updateField = update.first;
                const string &newValue = update.second;

                auto indexIt = indexes.find(updateField);
                if (indexIt != indexes.end())
                {
                    auto oldValueIt = records[i].find(updateField);

                    if (oldValueIt != records[i].end())
                    {
                        string oldValue = oldValueIt->second;

                        auto &positions = indexIt->second[oldValue];

                        positions.erase(
                            remove(positions.begin(), positions.end(),
                                   static_cast<int>(i)),
                            positions.end());
                        if (positions.empty())
                        {
                            indexIt->second.erase(oldValue);
                        }
                    }
                    indexIt->second[newValue].push_back(static_cast<int>(i));
                }
                records[i][updateField] = newValue;
            }
            updatedCount++;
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

void Table::deleteWhere(const string &field, const string &value)
{
    int deletedRecords = 0;
    for (auto it = records.begin(); it != records.end();)
    {
        const auto &currRecord = *it;
        auto fieldIt = currRecord.find(field);
        if (fieldIt != currRecord.end() && fieldIt->second == value)
        {
            it = records.erase(it);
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
        rebuildIndexes();
        cout << deletedRecords << " record(s) deleted successfully.\n";
    }
}

void Table::buildIndex(const string &field)
{
    indexes[field].clear();

    for (size_t i = 0; i < records.size(); i++)
    {
        auto it = records[i].find(field);
        if (it != records[i].end())
        {
            indexes[field][it->second].push_back(static_cast<int>(i));
        }
    }

    cout << "Index created successfully for field: " << field << "\n";
}

bool Table::saveTable(const string &path) const
{
    ofstream file;
    file.open(path);
    if (!file.is_open())
    {
        cout << "Error opening the file.\n";
        return false;
    }
    for (const auto &row : records)
    {
        bool firstField = true;
        for (const auto &record : row)
        {
            if (!firstField)
            {
                file << ";";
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

bool Table::loadTable(const string &path)
{
    ifstream file;
    file.open(path);
    if (!file.is_open())
    {
        cout << "Error loading the saved file.\n";
        return false;
    }

    records.clear();

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        map<string, string> record;
        stringstream ss(line);
        string token;
        while (getline(ss, token, ';'))
        {
            auto it = token.find('=');
            if (it == string::npos)
                continue;
            string key = token.substr(0, it);
            string value = token.substr(it + 1);
            if (key.empty() || value.empty())
                continue;
            record[key] = value;
        }
        if (!record.empty())
        {
            records.push_back(record);
        }
    }
    rebuildIndexes();
    return !file.bad();
}

vector<int> Table::indexedSearch(const string &field, const string &value) const
{
    vector<int> matchingPositions;

    auto indexIt = indexes.find(field);

    if (indexIt != indexes.end())
    {
        auto valueIt = indexIt->second.find(value);

        if (valueIt != indexIt->second.end())
        {
            matchingPositions = valueIt->second;
        }
    }
    return matchingPositions;
}

vector<int> Table::linearSearch(const string &field, const string &value) const
{
    vector<int> matchingPositions;

    for (size_t i = 0; i < records.size(); i++)
    {
        auto it = records[i].find(field);

        if (it != records[i].end() && it->second == value)
        {
            matchingPositions.push_back(static_cast<int>(i));
        }
    }
    return matchingPositions;
}

bool Table::hasIndex(const string& field) const{
    return indexes.find(field) != indexes.end();
}
