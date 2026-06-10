#include "../include/Database.h"
#include "../include/Parser.h"

#include <iostream>

using namespace std;

int main()
{
    Database db;
    Parser parser;

    string command;

    while(true)
    {
        cout << "MiniDB> ";

        getline(cin, command);

        if(command == "EXIT")
            break;

        auto tokens =
            parser.tokenize(command);

        if(tokens.empty())
            continue;

        if(tokens[0] == "CREATE" &&
           tokens[1] == "TABLE")
        {
            db.createTable(
                tokens[2]
            );
        }

        else if(tokens[0] == "SELECT")
        {
            db.selectAll(
                tokens[3]
            );
        }

        else if(tokens[0] == "INSERT")
        {
            string tableName = tokens[2];

            string values = tokens[3];

            values = values.substr(7, values.size() - 8);

            db.insertRecord(
                tableName,
                values
            );
        }
    }

    return 0;
}