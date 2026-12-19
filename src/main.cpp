#include "parser.hpp"
#include "database/database.hpp"
#include "command.hpp"
#include "commands/commandHandler.hpp"

#include <iostream>
#include <filesystem>

using namespace std;

int main()
{
    Database db;

    /*
    const string dbPath = "data/dataVault.db";

    if(filesystem::exists(dbPath)){
        if(!db.loadTable(dbPath)){
            cerr<<"Failed to load database.\n";
            return 1;
        }
    } else{
        cout<<"No saved database found.\n";
    }

    // Build index after loading the table:
    db.buildIndex("name");
    */

    while (true)
    {
        string input;
        if (!getline(cin, input))
            break;

        if (input.find_first_not_of(" \t\n\r") == string::npos)
            continue;

        vector<string> tokens = generateTokens(input);
        if (tokens.empty())
            continue;

        Command cmd = parseCommand(tokens);
        if (!cmd.isValid)
        {
            cout << "Invalid command.\n";
            continue;
        }

        if (cmd.type == "QUIT")
        {
            break;
        }
        executeCommand(cmd, db);
    }

    /*
    if(!db.saveTable(dbPath)){
        cerr<<"Failed to save database.\n";
        return 1;
    }

    cout<<"Database saved successfully.\n";
    */
    
    return 0;
} 