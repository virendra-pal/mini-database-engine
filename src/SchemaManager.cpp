// src/SchemaManager.cpp

#include "../include/SchemaManager.h"

#include <fstream>
#include <sstream>

using namespace std;

void SchemaManager::createSchema(
    const string& tableName,
    const vector<Column>& columns
)
{
    ofstream file(
        "data/schemas/" +
        tableName +
        ".schema"
    );

    for(const auto& column : columns)
    {
        file
        << column.name
        << ","
        << column.type
        << "\n";
    }
}

vector<Column> SchemaManager::loadSchema(
    const string& tableName
)
{
    vector<Column> columns;

    ifstream file(
        "data/schemas/" +
        tableName +
        ".schema"
    );

    string line;

    while(getline(file, line))
    {
        size_t pos = line.find(',');

        Column column;

        column.name =
            line.substr(0, pos);

        column.type =
            line.substr(pos + 1);

        columns.push_back(column);
    }

    return columns;
}

int SchemaManager::getColumnIndex(
    const string& tableName,
    const string& columnName
)
{
    vector<Column> schema =
        loadSchema(tableName);

    for(int i = 0;
        i < schema.size();
        i++
    ) {
        if(schema[i].name ==
           columnName)
        {
            return i;
        }
    }

    return -1;
}

vector<Column> SchemaManager::parseColumns(
    const string& schemaPart
)
{
    vector<Column> columns;

    string current;

    stringstream ss(schemaPart);

    while(getline(ss, current, ','))
    {
        stringstream colStream(current);

        string name;
        string type;

        colStream >> name >> type;

        columns.push_back(
        {
            name,
            type
        });
    }

    return columns;
}