#include "parser.h"
#include "database.h"

using namespace std;

void printHelp()
{
    cout << "Supported commands:\n"
         << "  INSERT key=value [key=value ...]  Add a record (any number of fields)\n"
         << "  SELECT ALL                        Show every record as a table\n"
         << "  HELP                              Show this message\n"
         << "  QUIT                              Exit the program\n"
         << "Example: INSERT name=Asha age=21\n";
}

int main()
{
    Database db;

    while (true)
    {
        string input;
        if(!getline(cin, input)) break;

        if (input.find_first_not_of(" \t\n\r") == string::npos)
            continue;

        vector<string> tokens = generateTokens(input);
        if (tokens.empty())
            continue;
        string command = toUpper(tokens[0]);

        if (command == "INSERT")
        {
            if (tokens.size() < 2)
            {
                cout << "INSERT command needs at least one key-value pair.\n";
                continue;
            }

            map<string, string> record;

            if (!parseFields(tokens, 1, record))
            {
                cout << "Invalid INSERT command.\n";
                continue;
            }
            db.insertRecord(record);
        }
        else if (command == "SELECT")
        {
            if (tokens.size() == 2 && toUpper(tokens[1]) == "ALL")
            {
                db.selectAll();
            }
            else
            {
                cout << "Error: Unsupported SELECT command. Type HELP for supported commands.\n";
            }
        }
        else if (command == "HELP")
        {
            printHelp();
        }
        else if (command == "QUIT")
        {
            return 0;
        }
        else
        {
            std::cout << "Error: unknown command '" << tokens[0] << "'. Type HELP for supported commands.\n";
        }
    }
    return 0;
}