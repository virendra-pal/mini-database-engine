Relational Database System/
│
├── data/
│   ├── tables/
│   └── schemas/
│
├── include/
│   ├── Database.h
│   ├── Table.h
│   ├── SchemaManager.h
│   ├── Parser.h
│   ├── QueryExecutor.h
│   ├── HashIndex.h
│   ├── BTreeIndex.h
│   └── BufferManager.h
│
├── src/
│   ├── main.cpp
│   ├── Database.cpp
│   ├── Table.cpp
│   ├── SchemaManager.cpp
│   ├── Parser.cpp
│   ├── QueryExecutor.cpp
│   ├── HashIndex.cpp
│   ├── BTreeIndex.cpp
│   └── BufferManager.cpp
│
└── README.md

1. Write code for Database.h after then Database.cpp then main.cpp
    Open "MSYS2 UCRT64" and go to curr directory 
    "/c/Users/Acer/Desktop/mini-database-engine" 
    and then compile Database.h
    "g++ src/main.cpp src/Database.cpp -o mini-database-engine"
    then execute "./mini-database-engine.exe" in "/data/tables/STUDENTS.db" will be created having data whatever you have mentioned.

main.cpp

#include "../include/Database.h"

#include <iostream>
#include <string>

using namespace std;

int main()
{
    Database db;

    string command;

    while(true)
    {
        cout << "MiniDB> ";

        getline(cin, command);

        if(command == "EXIT")
            break;

        if(command == "CREATE TABLE STUDENTS")
        {
            db.createTable("STUDENTS");
        }

        else if(command ==
                "INSERT INTO STUDENTS VALUES(1,Virendra,21)")
        {
            db.insertRecord(
                "STUDENTS",
                "1,Virendra,21"
            );
        }

        else if(command ==
                "SELECT * FROM STUDENTS")
        {
            db.selectAll("STUDENTS");
        }
    }

    return 0;
}

2.  CREATE, INSERT, SELECT
    Write code for Parser.h after then Parser.cpp then main.cpp
    Open "MSYS2 UCRT64" and go to curr directory 
    "/c/Users/Acer/Desktop/mini-database-engine" 
    and then compile
    "g++ src/*.cpp -o mini-database-engine"
    then execute "./mini-database-engine.exe" after then "/data/tables/EMP.db" will be created having data whatever you have mentioned.

    User Input -
    CREATE TABLE students (id, name, age);
    INSERT INTO students VALUES (1, John, 20);
    SELECT * FROM students;

main.cpp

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

            string values = "";

            for(int i = 4; i < tokens.size(); i++)
            {
                values += tokens[i];

                if(i != tokens.size() - 1)
                    values += " ";
            }

            db.insertRecord(
                tableName,
                values
            );
        }
    }

    return 0;
}


3.  WHERE  But it is valid only for ID, NAME, AGE
    Write Utility.h, Utility.cpp, QueryExecutor.h, QueryExecuter.cpp

    User Input -
    CREATE TABLE STUDENTS;
    INSERT INTO STUDENTS VALUES (1, John, 20);
    SELECT * FROM STUDENTS;
    SELECT * FROM STUDENTS WHERE AGE = 20;

main.cpp
#include "../include/Database.h"
#include "../include/Parser.h"
#include "../include/QueryExecutor.h"
#include "../include/Utility.h"

#include <iostream>

using namespace std;

int main()
{
    Database db;
    Parser parser;
    QueryExecutor executor;

    string command;

    while (true)
    {
        cout << "MiniDB> ";

        getline(
            cin,
            command
        );

        if (command == "EXIT")
            break;

        vector<string> tokens =
            parser.tokenize(
                command
            );

        if (tokens.empty())
            continue;

        if(
            tokens[0] == "CREATE" &&
            tokens[1] == "TABLE"
        ) {
            db.createTable(
                tokens[2]);
        }

        else if (tokens[0] == "INSERT")
        {
            string tableName =
                tokens[2];

            string record;

            for(int i = 4; i < tokens.size(); i++) {
                record += tokens[i];

                if (
                    i + 1 <
                    tokens.size()
                ) {
                    record += " ";
                }
            }

            db.insertRecord(
                tableName,
                record
            );
        }

        else if (tokens[0] == "SELECT")
        {
            if (tokens.size() == 4)
            {
                string value = tokens[3];
                if (
                    !value.empty() &&
                    value.back() == ';'
                ) {
                    value.pop_back();
                }
                db.selectAll(
                    value
                );
            }

            else if (
                tokens.size() >= 8 &&
                tokens[4] == "WHERE")
            {
                string tableName =
                    tokens[3];

                string columnName =
                    tokens[5];

                string value =
                    tokens[7];

                if (
                    !value.empty() &&
                    value.back() == ';'
                ) {
                    value.pop_back();
                }

                int columnIndex = -1;

                if (columnName == "ID")
                    columnIndex = 0;

                else if (columnName == "NAME")
                    columnIndex = 1;

                else if (columnName == "AGE")
                    columnIndex = 2;

                executor.selectWhere(
                    tableName,
                    columnIndex,
                    value
                );
            }
        }
    }
    return 0;
}


4. Dynamic WHERE it will crate schema also along with tables
    Write code for SchemaManager.h, SchemaManager.cpp and then main.cpp

    User Input -
    CREATE TABLE STUDENTS;
    INSERT INTO STUDENTS VALUES (1, John, 20);
    SELECT * FROM STUDENTS;
    SELECT * FROM STUDENTS WHERE AGE = 20;

main.cpp
#include "../include/Database.h"
#include "../include/Parser.h"
#include "../include/QueryExecutor.h"
#include "../include/Utility.h"
#include "../include/SchemaManager.h"

#include <bits/stdc++.h>

using namespace std;

int main()
{
    Database db;
    Parser parser;
    QueryExecutor executor;
    SchemaManager schemaManager;

    string command;

    while (true)
    {
        cout << "MiniDB> ";

        getline(
            cin,
            command);

        if (command == "EXIT")
            break;

        vector<string> tokens =
            parser.tokenize(
                command);

        if (tokens.empty())
            continue;

        if (
            tokens[0] == "CREATE" &&
            tokens[1] == "TABLE")
        {
            size_t openPos =
                command.find('(');

            size_t closePos =
                command.find(')');

            if (
                openPos == string::npos ||
                closePos == string::npos)
            {
                cout
                    << "Invalid CREATE TABLE syntax"
                    << endl;

                continue;
            }

            string tableName = tokens[2];

            string schemaPart =
                command.substr(
                    openPos + 1,
                    closePos - openPos - 1
                );

            vector<Column> columns =
                schemaManager.parseColumns(
                    schemaPart
                );

            db.createTable(
                tableName
            );

            schemaManager.createSchema(
                tableName,
                columns
            );
        }

        else if (tokens[0] == "INSERT")
        {
            string tableName =
                tokens[2];

            string record;

            for (int i = 4; i < tokens.size(); i++)
            {
                record += tokens[i];

                if (
                    i + 1 <
                    tokens.size())
                {
                    record += " ";
                }
            }

            db.insertRecord(
                tableName,
                record
            );
        }

        else if (tokens[0] == "SELECT")
        {
            if (tokens.size() == 4)
            {
                string value = tokens[3];
                if (
                    !value.empty() &&
                    value.back() == ';')
                {
                    value.pop_back();
                }
                db.selectAll(
                    value
                );
            }

            else if (
                tokens.size() >= 8 &&
                tokens[4] == "WHERE")
            {
                string tableName =
                    tokens[3];

                string columnName =
                    tokens[5];

                string value =
                    tokens[7];

                if (
                    !value.empty() &&
                    value.back() == ';'
                ) {
                    value.pop_back();
                }

                int columnIndex =
                    schemaManager.getColumnIndex(
                        tableName,
                        columnName
                    );

                executor.selectWhere(
                    tableName,
                    columnIndex,
                    value
                );
            }
        }
    }
    return 0;
}

5. UPDATE, DELETE, ORDER BY

CREATE TABLE EMP (ID INT, NAME STRING, SALARY INT);

INSERT INTO EMP VALUES (1, Veeru, 50000);

SELECT * FROM EMP;

SELECT * FROM EMP WHERE SALARY = 50000;

UPDATE EMP SET SALARY = 60000 WHERE ID = 1;

DELETE FROM EMP WHERE ID = 1;

SELECT * FROM EMP ORDER BY SALARY;
