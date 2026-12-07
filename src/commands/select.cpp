#include "select.h"

using namespace std;

void handleSelect(const Command& cmd, Database& db){
    if(cmd.conditionField.empty()){
        db.selectAll();
    } 
    else{
        db.selectWhere(cmd.conditionField, cmd.conditionValue);
    }
}