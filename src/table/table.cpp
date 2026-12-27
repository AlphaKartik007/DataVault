#include "table.hpp"
#include "../formatter.hpp"

#include <iostream>
#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

// Rebuild all existing indexes using current record positions.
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

void Table::displayRecords(const vector<map<string, string>> &records) const
{
    if (records.empty())
    {
        cout << "No records found.\n";
        return;
    }

    // Collect unique columns from all records to build table header.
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

    // Calculate required width for each column.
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
    int pos = static_cast<int>(records.size());

    records.push_back(record);

    // Update existing indexes with newly inserted record's position.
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

    // Find every record matching the WHERE condition
    for (size_t i = 0; i < records.size(); i++)
    {
        auto condition = records[i].find(field);

        // Update only if field exists and its value matches
        if (condition != records[i].end() && condition->second == value)
        {
            // Apply every field-value pair provided in UPDATE command.
            for (const auto &update : updates)
            {
                const string &updateField = update.first;
                const string &newValue = update.second;

                // Check whether field being updated has an index.
                auto indexIt = indexes.find(updateField);
                if (indexIt != indexes.end())
                {
                    // Find record's existing value for this indexed field.
                    auto oldValueIt = records[i].find(updateField);

                    if (oldValueIt != records[i].end())
                    {
                        string oldValue = oldValueIt->second;

                        // Get all record positions associated with the old value.
                        auto &positions = indexIt->second[oldValue];

                        // Remove this record's position from the old value's index.
                        positions.erase(
                            remove(positions.begin(), positions.end(),
                                   static_cast<int>(i)),
                            positions.end());

                        // Remove the old value's entry if no records use it anymore.
                        if (positions.empty())
                        {
                            indexIt->second.erase(oldValue);
                        }
                    }

                    // Add this record's position under its new value in index.
                    indexIt->second[newValue].push_back(static_cast<int>(i));
                }

                // Update the actual record after maintaining its index. 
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
        // Rebuild indexes because deleting records changes their positions.
        rebuildIndexes();
        cout << deletedRecords << " record(s) deleted successfully.\n";
    }
}

void Table::buildIndex(const string &field)
{
    indexes[field].clear();

    // Map each field value to the positions records containing that value.
    for (size_t i = 0; i < records.size(); i++)
    {
        auto it = records[i].find(field);
        if (it != records[i].end())
        {
            indexes[field][it->second].push_back(static_cast<int>(i));
        }
    }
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

    // Separate fields with ';' and store each field-value pair as key=value.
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
    
    file.close();
    return file.good();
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

    // Reconstruct records by parsing each saved field-value pair.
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

// Return the record positions associated with the requested indexed value.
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

// Check every record and collect positions matching the requested field value.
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

