#include "database.h"
#include "formatter.h"

#include <set>
#include <algorithm>

using namespace std;

void Database::insertRecord(map<string, string> record){
    table.push_back(record);
    cout<<"Record inserted successfully.\n";
}

void Database::selectAll(){
    if (table.empty())
    {
        cout << "Table is empty. Insert at least one record.";
        return;
    }
    vector<string> columns;
    set<string> seen;

    for (const auto &record : table)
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
        for (const auto &rec : table)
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
    for (const auto &record : table)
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
    cout << table.size() << " records\n";
}