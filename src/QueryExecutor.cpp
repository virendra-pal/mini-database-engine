#include "../include/QueryExecutor.h"
#include "../include/Utility.h"

#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
    Converts:

    "(1"
    " Veeru"
    " 20)"

    into:

    "1"
    "Veeru"
    "20"
*/
string cleanValue(string value)
{
    while(
        !value.empty() &&
        (
            value.front() == ' ' ||
            value.front() == '('
        )
    )
    {
        value.erase(
            value.begin()
        );
    }

    while(
        !value.empty() &&
        (
            value.back() == ' ' ||
            value.back() == ')' ||
            value.back() == ';'
        )
    )
    {
        value.pop_back();
    }

    return value;
}

/*
    SELECT * FROM table
    WHERE column=value
*/
void QueryExecutor::selectWhere(
    const string& tableName,
    int columnIndex,
    const string& value
)
{
    ifstream file(
        "data/tables/" +
        tableName +
        ".db"
    );

    string row;

    while(getline(file,row))
    {
        vector<string> cols =
            Utility::split(row, ',');

        for(auto &col : cols)
        {
            col = cleanValue(col);
        }

        if(
            columnIndex < cols.size() &&
            cols[columnIndex] == value
        )
        {
            cout
            << row
            << endl;
        }
    }
}

/*
    UPDATE table
    SET column=value
    WHERE column=value
*/
void QueryExecutor::updateWhere(
    const string& tableName,
    int searchColumn,
    const string& searchValue,
    int updateColumn,
    const string& newValue
)
{
    string path =
        "data/tables/" +
        tableName +
        ".db";

    ifstream file(path);

    vector<string> rows;

    string row;

    while(getline(file,row))
    {
        vector<string> cols =
            Utility::split(row, ',');

        for(auto &col : cols)
        {
            col = cleanValue(col);
        }

        if(
            cols[searchColumn]
            ==
            searchValue
        )
        {
            cols[updateColumn] =
                newValue;
        }

        string rebuilt =
            "(";

        for(
            int i = 0;
            i < cols.size();
            i++
        )
        {
            rebuilt += cols[i];

            if(
                i != cols.size()-1
            )
            {
                rebuilt += ", ";
            }
        }

        rebuilt += ");";

        rows.push_back(
            rebuilt
        );
    }

    file.close();

    ofstream out(path);

    for(auto &r : rows)
    {
        out
        << r
        << "\n";
    }
}

/*
    DELETE FROM table
    WHERE column=value
*/
void QueryExecutor::deleteWhere(
    const string& tableName,
    int columnIndex,
    const string& value
)
{
    string path =
        "data/tables/" +
        tableName +
        ".db";

    ifstream file(path);

    vector<string> rows;

    string row;

    while(getline(file,row))
    {
        vector<string> cols =
            Utility::split(row, ',');

        for(auto &col : cols)
        {
            col = cleanValue(col);
        }

        if(
            cols[columnIndex]
            !=
            value
        )
        {
            rows.push_back(
                row
            );
        }
    }

    file.close();

    ofstream out(path);

    for(auto &r : rows)
    {
        out
        << r
        << "\n";
    }
}

/*
    SELECT * FROM table
    ORDER BY column
*/
void QueryExecutor::orderBy(
    const string& tableName,
    int columnIndex
)
{
    ifstream file(
        "data/tables/" +
        tableName +
        ".db"
    );

    vector<vector<string>>
        rows;

    string row;

    while(getline(file,row))
    {
        vector<string> cols =
            Utility::split(row, ',');

        for(auto &col : cols)
        {
            col = cleanValue(col);
        }

        rows.push_back(
            cols
        );
    }

    sort(
        rows.begin(),
        rows.end(),
        [columnIndex]
        (
            const vector<string>& a,
            const vector<string>& b
        )
        {
            return
                a[columnIndex]
                <
                b[columnIndex];
        }
    );

    for(auto &row : rows)
    {
        cout << "(";

        for(
            int i = 0;
            i < row.size();
            i++
        )
        {
            cout << row[i];

            if(
                i != row.size()-1
            )
            {
                cout << ", ";
            }
        }

        cout << ");" << endl;
    }
}