#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <unordered_map>

class Database
{
    private:
    std::vector<std::map<std::string, std::string>> table;
    std::unordered_map
    <std::string, std::unordered_map
    <std::string, std::vector<int>>> indexes;
    void displayRecords(const std::vector<std::map<std::string, std::string>>& records);
    void rebuildIndexes();
    std::vector<int> indexedSearch(const std::string& field, const std::string& value) const;
    std::vector<int> linearSearch(const std::string& field, const std::string& value) const;

    public:
    void insertRecord(std::map<std::string, std::string> record);
    void selectAll();
    void selectWhere(const std::string& field, const std::string& value);
    void updateWhere(const std::string& field,
                     const std::string& value,
                     const std::map<std::string, std::string>& updates);
    void deleteWhere(const std::string& field, const std::string& value);
    bool saveTable(const std::string& path) const;
    bool loadTable(const std::string& path);
    void buildIndex(const std::string& field);
    void loadTestData(const std::vector<std::map<std::string, std::string>>& records);
    void runBenchmark();
};

#endif