mini-database-engine/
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

2. Write code for Parser.h after then Parser.cpp then main.cpp
    Open "MSYS2 UCRT64" and go to curr directory 
    "/c/Users/Acer/Desktop/mini-database-engine" 
    and then compile Database.h
    "g++ src/*.cpp -o mini-database-engine"
    then execute "./mini-database-engine.exe" in "/data/tables/EMP.db" will be created having data whatever you have mentioned.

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