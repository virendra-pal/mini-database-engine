#pragma once

#include <string>
using namespace std;

class Database
{
public:
    void createTable(const string& tableName);
    void insertRecord(const string& tableName,
                      const string& record);
    void selectAll(const string& tableName);
};