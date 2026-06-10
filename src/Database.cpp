#include "../include/Database.h"

#include <fstream>
#include <iostream>

using namespace std;

void Database::createTable(const string& tableName)
{
    ofstream file("data/tables/" + tableName + ".db");

    if(file)
        cout << "Table Created\n";
    else
        cout << "Failed\n";
}

void Database::insertRecord(
        const string& tableName,
        const string& record)
{
    ofstream file(
        "data/tables/" + tableName + ".db",
        ios::app
    );

    file << record << "\n";
}

void Database::selectAll(
        const string& tableName)
{
    ifstream file(
        "data/tables/" + tableName + ".db"
    );

    string row;

    while(getline(file,row))
    {
        cout << row << endl;
    }
}