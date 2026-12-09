#include "parser.h"
#include "database.h"
#include "command.h"
#include "commands/commandHandler.h"

using namespace std;

int main()
{
    Database db;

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
        string command = toUpper(tokens[0]);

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
    return 0;
}