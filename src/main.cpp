#include "parser.hpp"
#include "database/database.hpp"
#include "command.hpp"
#include "commands/commandHandler.hpp"
#include "tests/tests.hpp"

#include <iostream>
#include <filesystem>

using namespace std;

const string DIRECTORY = "data";

int main(int argc, char* argv[])
{
    if(argc == 2 && string(argv[1]) == "--test"){
        return runTests() ? 0 : 1;
    }
    Database db;

    if(!db.loadAll(DIRECTORY)){
        cerr<<"Failed to load database!\n";
        return 1;
    }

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

    if(!db.saveAll(DIRECTORY)){
        cerr<<"Failed to save database.\n";
        return 1;
    }

    cout<<"Database saved successfully.\n";
    
    return 0;
} 