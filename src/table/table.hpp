#ifndef TABLE_HPP
#define TABLE_HPP

#include <vector>
#include <string>
#include <map>
#include <unordered_map>

class Table{
    private:
    std::vector<std::map<std::string, std::string>> records; // Stores records, where each record maps field names to their values.
    std::unordered_map
    <std::string, std::unordered_map
    <std::string, std::vector<int>>> indexes; // Maps field values to the positions of matching records.
    void displayRecords(const std::vector<std::map<std::string, std::string>>& records) const;
    void rebuildIndexes();

    public:
    void insertRecord(std::map<std::string, std::string> record);
    void selectAll();
    void selectWhere(const std::string& field, const std::string& value);
    void updateWhere(const std::string& field,
                     const std::string& value,
                     const std::map<std::string, std::string>& updates);
    void deleteWhere(const std::string& field, const std::string& value);
    void buildIndex(const std::string& field);
    bool saveTable(const std::string& path) const;
    bool loadTable(const std::string& path);
    std::vector<int> indexedSearch(const std::string& field, const std::string& value) const;
    std::vector<int> linearSearch(const std::string& field, const std::string& value) const;
};

#endif