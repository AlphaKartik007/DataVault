#include "commandHandler.hpp"

#include <iostream>

using namespace std;

void executeCommand(const Command &cmd, Database &db)
{
    // Database level commands:
    if(cmd.type == "CREATE"){
        db.createTable(cmd.tableName);
        return;
    }
    else if(cmd.type == "USE"){
        db.useTable(cmd.tableName);
        return;
    }
    else if (cmd.type == "HELP")
    {
        // Print help information
        cout << "Supported commands:\n"
             << "  CREATE TABLE name -> Creates a new table named 'name'/\n"
             << "  USE TABLE name -> Selects table named 'name'\n"
             << "  INSERT key=value key=value ... -> Add a record (any number of fields).\n"
             << "  SELECT ALL -> Show every record as a table.\n"
             << "  SELECT WHERE key=value -> Show matching records.\n"
             << "  UPDATE WHERE key=value SET key=value -> Update a record with matching fields.\n"
             << "  DELETE WHERE key=value -> Delete matching record(s).\n"
             << "  INDEX field -> Build an index on specified field.\n"
             << "  HELP -> To know all supported commands.\n"
             << "  QUIT -> Exit the program.\n"
             << "Example: INSERT name=Asha age=21\n";
        return;
    }

    // Get the currently selected table for table-level operations.
    Table* table = db.getActiveTable();

    // Table level commands:

    // Prevent table-level operations when no table is selected.
    if (table == nullptr){
        cout << "Please select a table first using USE TABLE.\n";
        return;
    }
    if(cmd.type == "INSERT"){
        table->insertRecord(cmd.fields);
    }
    // An empty condition field indicates SELECT ALL; otherwise, perform SELECT WHERE.
    else if (cmd.type == "SELECT")
    {
        if (cmd.conditionField.empty())
        {
            table->selectAll();
        }
        else
        {
            table->selectWhere(cmd.conditionField, cmd.conditionValue);
        }
    }
    else if (cmd.type == "UPDATE")
    {
        table->updateWhere(
            cmd.conditionField,
            cmd.conditionValue,
            cmd.fields
        );
    }
    else if(cmd.type == "DELETE")
    {
        table->deleteWhere(
            cmd.conditionField,
            cmd.conditionValue
        );
    }
    else if(cmd.type == "INDEX")
    {
        table->buildIndex(cmd.conditionField);
        cout<<"Index created successfully for field: "
            <<cmd.conditionField<<"\n";
    }
    else
    {
        cout << "Unsupported command.\n";
    }
}