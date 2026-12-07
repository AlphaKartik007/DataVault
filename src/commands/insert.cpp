#include "insert.h"

using namespace std;

void handleInsert(const Command& cmd, Database& db){
    db.insertRecord(cmd.fields);
}