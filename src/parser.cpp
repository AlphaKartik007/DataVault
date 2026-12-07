#include "parser.h"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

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