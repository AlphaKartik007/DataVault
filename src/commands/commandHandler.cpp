#include "commandHandler.h"
#include "select.h"
#include "insert.h"

#include <iostream>

using namespace std;

void executeCommand(const Command &cmd, Database &db)
{
    if (cmd.type == "INSERT")
    {
        handleInsert(cmd, db);
    }
    else if (cmd.type == "SELECT")
    {
        handleSelect(cmd, db);
    }
    else if (cmd.type == "HELP")
    {
        // Print help information
        cout << "Supported commands:\n"
             << "  INSERT key=value [key=value ...]  Add a record (any number of fields)\n"
             << "  SELECT ALL                        Show every record as a table\n"
             << "  HELP                              Show this message\n"
             << "  QUIT                              Exit the program\n"
             << "Example: INSERT name=Asha age=21\n";
    }
    else
    {
        cout << "Unsupported command.\n";
    }
}