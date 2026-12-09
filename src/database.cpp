#include "database.hpp"
#include "formatter.hpp"

#include <set>
#include <algorithm>

using namespace std;

void Database::displayRecords(const std::vector<std::map<std::string, std::string>>& records){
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

void Database::insertRecord(map<string, string> record){
    table.push_back(record);
    cout<<"Record inserted successfully.\n";
}

void Database::selectAll(){
    displayRecords(table);
}

void Database::selectWhere(const std::string& field, const std::string& value){
    std::vector<std::map<std::string, std::string>> matchingRecords;

    for(const auto& record : table){
        auto it = record.find(field);
        if(it != record.end() && it->second == value){
            matchingRecords.push_back(record);
        }
    }
    displayRecords(matchingRecords);
}

void Database::updateWhere(const std:: string& field, 
                            const std::string& value, 
                            const std::map<std::string, std::string>& updates){
    int updatedCount = 0;
    for(auto& record : table){
        auto it = record.find(field);
        if(it != record.end() && it->second == value){
            for(auto& update : updates){
                record[update.first] = update.second;
                updatedCount++;
            }
        }
    }
    
    if(updatedCount == 0){
        cout<<"No matching records found.\n";
    }else{
        cout<<updatedCount<<" record(s) updated successfully.\n";
    }
}
void Database::deleteWhere(const std::string& field, const std::string& value){
    int deletedRecords = 0;
    for(auto it = table.begin(); it != table.end();){
        const auto& currRecord = *it;
        auto fieldIt = currRecord.find(field);
        if(fieldIt != currRecord.end() && fieldIt->second == value){
            it = table.erase(it);
            deletedRecords++;
        } else{
            it++;
        }
    }
    if(deletedRecords == 0){
        cout<<"No matching records found.\n";
    } else{
        cout<<deletedRecords<<" record(s) deleted successfully.\n";
    }
}
