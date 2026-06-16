#pragma once

#include <string>
#include <vector>
using namespace std;

struct Column
{
    string name;
    string type;
};

class SchemaManager
{
public:

    void createSchema(
        const string& tableName,
        const vector<Column>& columns
    );

    vector<Column> loadSchema(
        const string& tableName
    );

    int getColumnIndex(
        const string& tableName,
        const string& columnName
    );

    vector<Column> parseColumns(
        const string& schemaPart
    );
};