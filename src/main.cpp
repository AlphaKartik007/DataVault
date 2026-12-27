#include "parser.hpp"
#include "database/database.hpp"
#include "command.hpp"
#include "commands/commandHandler.hpp"
#include "tests/tests.hpp"

#include <iostream>

using namespace std;

const string DIRECTORY = "data";

int main(int argc, char* argv[])
{
    // Run automated tests when the program is launched with --test.
    if(argc == 2 && string(argv[1]) == "--test"){
        return runTests() ? 0 : 1;
    }

    // Initialize the database and load previously saved tables.
    Database db;

    if(!db.loadAll(DIRECTORY)){
        cerr<<"Failed to load database!\n";
        return 1;
    }

    // Read and process commands until the user exits or input ends.
    while (true)
    {
        string input;
        if (!getline(cin, input))
            break;

        // Ignore empty or whitespace-only input.
        if (input.find_first_not_of(" \t\n\r") == string::npos)
            continue;

        // Convert the input into tokens and parse it into a Command object.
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