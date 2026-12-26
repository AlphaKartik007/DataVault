#include "tests.hpp"
#include "table/table.hpp"

#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

bool testInsert(){
    Table table;

    map<string, string> record = {
        {"name", "Asha"},
        {"city", "Noida"}
    };

    table.insertRecord(record);

    vector<int> result = table.linearSearch("name", "Asha");

    return result.size()==1;
}

bool testSelectWhere(){
    Table table;

    table.insertRecord({{"name", "Asha"}, {"city", "Noida"}});
    table.insertRecord({{"name", "Amit"}, {"city", "Delhi"}});

    ostringstream output;
    streambuf* oldCout = std::cout.rdbuf(output.rdbuf());

    table.selectWhere("name", "Asha");

    std::cout.rdbuf(oldCout);

    string result = output.str();

    return result.find("Asha") != string::npos &&
            result.find("Amit") == string::npos;
}

bool testUpdateWhere(){
    Table table;

    table.buildIndex("name");

    table.insertRecord({{"name", "Asha"},{"city", "Noida"}});
    table.insertRecord({{"name", "Rahul"},{"city", "Delhi"}});

    map<string, string> updates = {{"name", "Ananya"}};

    table.updateWhere("city", "Noida", updates);

    vector<int> oldResult = table.indexedSearch("name", "Asha");
    vector<int> newResult = table.indexedSearch("name", "Ananya");

    return oldResult.empty() && newResult.size() == 1;
}

bool testDeleteWhere(){
    Table table;

    table.buildIndex("name");

    table.insertRecord({{"name", "Asha"}, {"city", "Noida"}});
    table.insertRecord({{"name", "Rahul"}, {"city", "Delhi"}});
    table.insertRecord({{"name", "Vijay"}, {"city", "Delhi"}});

    table.deleteWhere("city", "Delhi");

    vector<int> deletedRahul = table.indexedSearch("name", "Rahul");
    vector<int> deletedVijay = table.indexedSearch("name", "Vijay");
    vector<int> remainingResult = table.indexedSearch("name", "Asha");

    return  deletedRahul.empty() &&
            deletedVijay.empty() &&
            remainingResult.size() == 1 &&
            remainingResult[0] == 0;
}

bool testIndexedLookup(){
    Table table;

    table.insertRecord({{"name", "Asha"}, {"city", "Noida"}});
    table.insertRecord({{"name", "Rahul"}, {"city", "Delhi"}});
    table.insertRecord({{"name", "Asha"}, {"city", "Meerut"}});

    table.buildIndex("name");

    vector<int> indexedResult = table.indexedSearch("name", "Asha");
    vector<int> linearResult = table.linearSearch("name", "Asha");

    vector<int> missingResult = table.indexedSearch("name", "Kartik");

    return indexedResult == linearResult &&
           indexedResult.size() == 2 &&
           missingResult.empty();
}

void runTest(const string& testName, bool result, int& passed, int& failed){
    if(result){
        cout<<"[PASS] "<<testName<<'\n';
        passed++;
    } else{
        cout<<"[FAIL] "<<testName<<'\n';
        failed++;
    }
}

bool runTests(){
    int passed = 0;
    int failed = 0;

    // Tests
    runTest("testInsert",testInsert(), passed, failed);
    runTest("testSelectWhere",testSelectWhere(), passed, failed);
    runTest("testUpdateWhere",testUpdateWhere(), passed, failed);
    runTest("testDeleteWhere",testDeleteWhere(), passed, failed);
    runTest("testIndexedLookup",testIndexedLookup(), passed, failed);

    std::cout<<"\n------------------------\n";
    std::cout<<"Tests passed: "<<passed<<'\n';
    std::cout<<"Tests failed: "<<failed<<'\n';
    std::cout<<"------------------------\n";

    return failed==0;
}