#include "parser.hpp"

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

bool parseFields(const vector<string> &tokens, size_t from, map<string, string> &record)
{
    for (size_t i = from; i < tokens.size(); i++)
    {
        string tok = tokens[i];

        // Split each token into a key and value using '=' as the separator.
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
        // Reject duplicate keys to avoid overwriting existing values.
        if (record.find(key) != record.end())
        {
            cout << "Duplicate key\n";
            return false;
        }
        record[key] = value;
    }
    return true;
}

Command parseCommand(const std::vector<std::string> &tokens){
    Command cmd;

    if(tokens.empty())return cmd;

    // Identify the command using its first token (case-insensitive).
    cmd.type = toUpper(tokens[0]);

    // Validate the syntax and extract the table name.
    if(cmd.type == "CREATE" || cmd.type == "USE"){
        if(tokens.size() != 3){
            return cmd;
        }
        if(toUpper(tokens[1]) != "TABLE"){
            return cmd;
        }
        if(tokens[2].empty()){
            return cmd;
        }
        cmd.tableName = tokens[2];
        cmd.isValid = true;
        return cmd;
    }
    // Parse all remaining tokens as field-value pairs.
    if(cmd.type == "INSERT"){
        if(tokens.size() < 2){
            return cmd;
        }
        
        if(parseFields(tokens, 1, cmd.fields)){
            cmd.isValid = true;
        }
        return cmd;
    } 
    // Handle SELECT ALL and SELECT WHERE separately.
    else if(cmd.type == "SELECT"){
        if(tokens.size() == 2 && toUpper(tokens[1]) == "ALL"){
            cmd.isValid = true;
        }
        if(tokens.size() == 3 && toUpper(tokens[1]) == "WHERE"){
            std::map<std::string, std::string> condition;
            if(parseFields(tokens, 2, condition)){
                cmd.conditionField = condition.begin()->first;
                cmd.conditionValue = condition.begin()->second;
                cmd.isValid = true;
            }
        }
        return cmd;
    }
    // Validate the WHERE and SET clauses before extracting update fields.
    else if(cmd.type == "UPDATE"){
        if(tokens.size() < 5){
            return cmd;
        }
        if(toUpper(tokens[1]) != "WHERE" ||
            toUpper(tokens[3]) != "SET")
            {
                return cmd;
            }
        map<string, string> condition;
        if(!parseFields(vector<string>{tokens[2]}, 0, condition)){
            return cmd;
        }
        if(condition.size() != 1){
            return cmd;
        }
        if(!parseFields(tokens, 4, cmd.fields)){
            return cmd;
        }

        cmd.conditionField = condition.begin()->first;
        cmd.conditionValue = condition.begin()->second;

        cmd.isValid = true;
        return cmd;
    }
    // Validate the WHERE condition and extract its field-value pair.
    else if(cmd.type == "DELETE"){
        if(tokens.size() != 3){
            return cmd;
        }
        if(toUpper(tokens[1]) != "WHERE"){
            return cmd;
        }
        map<string, string> condition;
        if(!parseFields(tokens, 2, condition)){
            return cmd;
        }
        cmd.conditionField = condition.begin()->first;
        cmd.conditionValue = condition.begin()->second;
        cmd.isValid = true;

        return cmd;
    }
    // Store the field for which an index should be created.
    else if(cmd.type == "INDEX"){
        if(tokens.size() == 2 && tokens[1].size() > 0){
            cmd.conditionField = tokens[1];
            cmd.isValid = true;
        }
        return cmd;
    }
    else if(cmd.type == "HELP"){
        if(tokens.size() == 1)cmd.isValid = true;

        return cmd;
    }
    else if(cmd.type == "QUIT"){
        if(tokens.size() == 1)cmd.isValid = true;

        return cmd;
    }

    return cmd;
}
