#include "commandHandler.hpp"

#include <iostream>

using namespace std;

void executeCommand(const Command &cmd, Database &db)
{
    if (cmd.type == "INSERT")
    {
        db.insertRecord(cmd.fields);
    }
    else if (cmd.type == "SELECT")
    {
        if (cmd.conditionField.empty())
        {
            db.selectAll();
        }
        else
        {
            db.selectWhere(cmd.conditionField, cmd.conditionValue);
        }
    }
    else if (cmd.type == "UPDATE")
    {
        db.updateWhere(
            cmd.conditionField,
            cmd.conditionValue,
            cmd.fields
        );
    }
    else if(cmd.type == "DELETE")
    {
        db.deleteWhere(
            cmd.conditionField,
            cmd.conditionValue
        );
    }
    else if(cmd.type == "INDEX")
    {
        db.buildIndex(cmd.conditionField);
    }
    else if (cmd.type == "HELP")
    {
        // Print help information
        cout << "Supported commands:\n"
             << "  INSERT key=value key=value ... -> Add a record (any number of fields).\n"
             << "  SELECT ALL -> Show every record as a table.\n"
             << "  SELECT WHERE key=value -> Show matching records.\n"
             << "  UPDATE WHERE key=value SET key=value -> Update a record with matching fields.\n"
             << "  DELETE WHERE key=value -> Delete matching record(s).\n"
             << "  INDEX field -> Build an index on specified field.\n"
             << "  HELP -> To know all supported commands.\n"
             << "  QUIT -> Exit the program.\n"
             << "Example: INSERT name=Asha age=21\n";
    }
    else
    {
        cout << "Unsupported command.\n";
    }
}