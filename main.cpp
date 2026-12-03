#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <set>
#include <cctype>
#include <algorithm>

using namespace std;

vector<string> generateTokens(string &input)
{
    vector<string> tokens;
    stringstream ss(input);
    string token;
    while (ss >> token)
        tokens.push_back(token);

    return tokens;
}

string toUpper(string token)
{
    transform(token.begin(), token.end(), token.begin(), [](unsigned char c)
              { return toupper(c); });

    return token;
}

bool parseFields(vector<string> &tokens, size_t from, map<string, string> &record)
{
    for (size_t i = from; i < tokens.size(); i++)
    {
        string tok = tokens[i];
        size_t pos = tok.find('=');

        if (pos == string::npos)
        {
            return false;
        }

        string key = tok.substr(0, pos);
        string value = tok.substr(pos + 1);

        if (key.empty() || value.empty())
        {
            return false;
        }
        if (record.find(key) != record.end())
        {
            cout << "Duplicate key\n";
            return false;
        }
        record[key] = value;
    }
    return true;
}

void handleInsert(vector<string> &tokens, vector<map<string, string>> &table)
{
    if (tokens.size() < 2)
    {
        cout << "INSERT command needs at least one key-value pair.\n";
        return;
    }
    map<string, string> record;
    if (!parseFields(tokens, 1, record))
    {
        cout << "Invalid INSERT command.\n";
        return;
    }
    table.push_back(record);
    cout << "Record inserted successfully.\n";
}

void printBorder(const vector<size_t> &widths);
void printRow(const vector<string> &cells,
              const vector<size_t> &widths);

void handleSelectAll(vector<map<string, string>> &table)
{
    if (table.empty())
    {
        cout << "Table is empty. Insert at least one record.";
        return;
    }
    vector<string> columns;
    set<string> seen;

    for (const auto &record : table)
    {
        for (const auto &rec : record)
        {
            if (seen.find(rec.first) == seen.end())
            {
                columns.push_back(rec.first);
                seen.insert(rec.first);
            }
        }
    }

    vector<size_t> widths;
    for (const string &col : columns)
    {
        size_t w = col.size();
        for (const auto &rec : table)
        {
            auto it = rec.find(col);
            if (it != rec.end())
            {
                w = max(w, it->second.size());
            }
        }
        widths.push_back(max<std::size_t>(w, 1));
    }

    printBorder(widths);
    printRow(columns, widths);
    printBorder(widths);
    for (const auto &record : table)
    {
        vector<string> cells;
        for (const string &col : columns)
        {
            auto it = record.find(col);
            cells.push_back(it != record.end() ? it->second : "-");
        }
        printRow(cells, widths);
    }
    printBorder(widths);
    cout << table.size() << " records\n";
}

void printHelp()
{
    cout << "Supported commands:\n"
         << "  INSERT key=value [key=value ...]  Add a record (any number of fields)\n"
         << "  SELECT ALL                        Show every record as a table\n"
         << "  HELP                              Show this message\n"
         << "  QUIT                              Exit the program\n"
         << "Example: INSERT name=Asha age=21\n";
}

void printBorder(const vector<size_t> &widths)
{
    cout << "+";
    for (size_t w : widths)
    {
        cout << string(w + 2, '-') << '+';
    }
    cout << '\n';
}

void printRow(const vector<string> &cells, const vector<size_t> &widths)
{
    cout << '|';
    for (size_t i = 0; i < cells.size(); i++)
    {
        cout << ' ' << cells[i] << string(widths[i] - cells[i].size(), ' ') << " |";
    }
    cout << '\n';
}

int main()
{
    vector<map<string, string>> table;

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
            handleInsert(tokens, table);
        }
        else if (command == "SELECT")
        {
            if (tokens.size() == 2 && toUpper(tokens[1]) == "ALL")
            {
                handleSelectAll(table);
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