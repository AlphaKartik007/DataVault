#include "database.hpp"
#include "formatter.hpp"

#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <chrono>

using namespace std;

void Database::rebuildIndexes()
{
    for (auto &index : indexes)
    {
        index.second.clear();

        const string &field = index.first;

        for (size_t i = 0; i < table.size(); i++)
        {
            auto it = table[i].find(field);
            if (it != table[i].end())
            {
                index.second[it->second].push_back(static_cast<int>(i));
            }
        }
    }
}

void Database::displayRecords(const vector<map<string, string>> &records)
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

void Database::insertRecord(map<string, string> record)
{
    int pos = table.size();

    table.push_back(record);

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

void Database::selectAll()
{
    displayRecords(table);
}

vector<int> Database::indexedSearch(const string &field, const string &value) const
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

vector<int> Database::linearSearch(const string &field, const string &value) const
{
    vector<int> matchingPositions;

    for (size_t i = 0; i < table.size(); i++)
    {
        auto it = table[i].find(field);

        if (it != table[i].end() && it->second == value)
        {
            matchingPositions.push_back(static_cast<int>(i));
        }
    }
    return matchingPositions;
}

void Database::selectWhere(const string &field, const string &value)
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
                matchingRecords.push_back(table[pos]);
            }
        }
    }
    else
    {
        // Fallback: Linear search
        cout << "[Debug] Using linear scan for field: " << field << '\n';
        for (const auto &record : table)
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

void Database::updateWhere(const string &field,
                           const string &value,
                           const map<string, string> &updates)
{
    int updatedCount = 0;

    for (size_t i = 0; i < table.size(); i++)
    {
        auto condition = table[i].find(field);

        if (condition != table[i].end() && condition->second == value)
        {
            for (const auto &update : updates)
            {
                const string &updateField = update.first;
                const string &newValue = update.second;

                auto indexIt = indexes.find(updateField);
                if (indexIt != indexes.end())
                {
                    auto oldValueIt = table[i].find(updateField);

                    if (oldValueIt != table[i].end())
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
                table[i][updateField] = newValue;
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

void Database::deleteWhere(const string &field, const string &value)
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
        rebuildIndexes();
        cout << deletedRecords << " record(s) deleted successfully.\n";
    }
}

bool Database::saveTable(const string &path) const
{
    ofstream file;
    file.open(path);
    if (!file.is_open())
    {
        cout << "Error opening the file.\n";
        return false;
    }
    for (const auto &records : table)
    {
        bool firstField = true;
        for (const auto &record : records)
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

bool Database::loadTable(const string &path)
{
    ifstream file;
    file.open(path);
    if (!file.is_open())
    {
        cout << "Error loading the saved file.\n";
        return false;
    }

    table.clear();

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
            table.push_back(record);
        }
    }
    rebuildIndexes();
    return !file.bad();
}

void Database::buildIndex(const string &field)
{
    indexes[field].clear();

    for (size_t i = 0; i < table.size(); i++)
    {
        auto it = table[i].find(field);
        if (it != table[i].end())
        {
            indexes[field][it->second].push_back(static_cast<int>(i));
        }
    }

    cout << "Index created successfully for field: " << field << "\n";
}

void Database::loadTestData(const vector<map<string, string>> &records)
{
    table = records;
    rebuildIndexes();
}

void Database::runBenchmark()
{
    Database testDB;

    vector<map<string, string>> testData;

    // Generate 50,000 test records
    for (int i = 0; i < 50000; i++)
    {
        map<string, string> record;

        record["name"] = "person" + to_string(i);
        record["city"] = "city" + to_string(i);
        record["sr. no."] = to_string(i + 1);

        testData.push_back(record);
    }

    // Load records into temporary database
    testDB.loadTestData(testData);

    // Build Index on name
    testDB.buildIndex("name");

    const string target = "person49999";
    const int repetitions = 100;

    size_t linearMatches = 0;
    size_t indexedMatches = 0;

    // Measure linear search
    auto linearStart = chrono::steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        linearMatches += testDB.linearSearch("name", target).size();
    }

    auto linearEnd = chrono::steady_clock::now();

    // Measure indexed search
    auto indexedStart = chrono::steady_clock::now();

    for (int i = 0; i < repetitions; i++)
    {
        indexedMatches += testDB.indexedSearch("name", target).size();
    }

    auto indexedEnd = chrono::steady_clock::now();

    // Get results for comparison
    vector<int> linearResult = testDB.linearSearch("name", target);
    vector<int> indexedResult = testDB.indexedSearch("name", target);

    cout << "========== SEARCH RESULT COMPARISON ==========\n";

    if (!linearResult.empty() && !indexedResult.empty())
    {
        cout << "Linear Search Result:\n";
        for (int pos : linearResult)
        {
            testDB.displayRecords({testData[pos]});
        }

        cout << "Indexed Search Result:\n";
        for (int pos : indexedResult)
        {
            testDB.displayRecords({testData[pos]});
        }
    }
    else
    {
        cout << "No matching records found.\n";
    }

    cout << "Results identical: "
         << (linearResult == indexedResult ? "YES" : "NO") << '\n';

    // Calculate execution times
    auto linearTime = chrono::duration<double, milli>(
                          linearEnd - linearStart)
                          .count();

    auto indexedTime = chrono::duration<double, milli>(
                           indexedEnd - indexedStart)
                           .count();

    cout << "========== BENCHMARK RESULTS ==========\n";

    cout << "Records: " << testData.size() << '\n';
    cout << "Search repetitions: " << repetitions << '\n';

    cout << "Linear search time: " << linearTime << " ms\n";
    cout << "Indexed search time: " << indexedTime << " ms\n";

    if (indexedTime > 0)
    {
        cout << "Speedup: " << linearTime / indexedTime << "x\n";
    }

    cout << "Linear matches: " << linearMatches << '\n';
    cout << "Indexed matches: " << indexedMatches << '\n';
}