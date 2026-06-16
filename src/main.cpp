#include "../include/Database.h"
#include "../include/Parser.h"
#include "../include/QueryExecutor.h"
#include "../include/SchemaManager.h"
#include "../include/Utility.h"

#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main()
{
    Database db;
    Parser parser;
    QueryExecutor executor;
    SchemaManager schemaManager;
    Utility utility;

    string command;

    while (true)
    {
        cout << "MiniDB> ";

        getline(cin, command);

        if (command == "EXIT")
        {
            break;
        }

        vector<string> tokens =
            parser.tokenize(command);

        if (tokens.empty())
        {
            continue;
        }

        /*
            CREATE TABLE EMP
            (
                ID INT,
                NAME STRING,
                SALARY INT
            );
        */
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

            string tableName =
                command.substr(
                    13,
                    openPos - 13);

            while (
                !tableName.empty() &&
                tableName.back() == ' ')
            {
                tableName.pop_back();
            }

            string schemaPart =
                command.substr(
                    openPos + 1,
                    closePos - openPos - 1);

            vector<Column> columns =
                schemaManager.parseColumns(
                    schemaPart);

            db.createTable(
                tableName);

            schemaManager.createSchema(
                tableName,
                columns);

            cout
                << "Table Created"
                << endl;
        }

        /*
            INSERT INTO EMP
            VALUES (1, Veeru, 50000);
        */
        else if (
            tokens[0] == "INSERT")
        {
            string tableName =
                tokens[2];

            size_t openPos =
                command.find('(');

            size_t closePos =
                command.find_last_of(')');

            if (
                openPos == string::npos ||
                closePos == string::npos)
            {
                cout
                    << "Invalid INSERT syntax"
                    << endl;

                continue;
            }

            string record =
                command.substr(
                    openPos + 1,
                    closePos - openPos - 1);

            vector<Column> schema =
                schemaManager.loadSchema(
                    tableName);

            vector<string> values =
                utility.split(record, ',');

            if (
                values.size() !=
                schema.size())
            {
                cout
                    << "Column count mismatch"
                    << endl;

                continue;
            }

            bool valid = true;

            for (
                int i = 0;
                i < schema.size();
                i++)
            {
                while (
                    !values[i].empty() &&
                    values[i].front() == ' ')
                {
                    values[i].erase(
                        values[i].begin());
                }

                while (
                    !values[i].empty() &&
                    values[i].back() == ' ')
                {
                    values[i].pop_back();
                }

                if (
                    schema[i].type == "INT")
                {
                    if (!utility.isInteger(
                            values[i]
                        ))
                    {
                        cout
                            << "Invalid INT value for "
                            << schema[i].name
                            << endl;

                        valid = false;

                        break;
                    }
                }
            }

            if (!valid)
            {
                continue;
            }

            db.insertRecord(
                tableName,
                record);

            cout
                << "Record Inserted"
                << endl;
        }


        /*
            SELECT * FROM EMP
            ORDER BY SALARY / NAME / AGE;
        */
        else if (
            tokens[0] == "SELECT" &&
            tokens.size() >= 7 &&
            tokens[4] == "ORDER" &&
            tokens[5] == "BY")
        {
            string tableName =
                tokens[3];

            string columnName =
                tokens[6];

            if (
                !columnName.empty() &&
                columnName.back() == ';')
            {
                columnName.pop_back();
            }

            int columnIndex =
                schemaManager
                    .getColumnIndex(
                        tableName,
                        columnName);


            if(columnIndex == -1)
            {
                cout
                << "Column not found"
                << endl;

                continue;
            }

            executor.orderBy(
                tableName,
                columnIndex);
        }


        /*
            SELECT * FROM EMP;
        */
        else if (
            tokens[0] == "SELECT" &&
            command.find("WHERE") == string::npos)
        {
            string tableName =
                tokens[3];

            if (
                !tableName.empty() &&
                tableName.back() == ';')
            {
                tableName.pop_back();
            }

            db.selectAll(
                tableName);
        }

        
        /*
            SELECT * FROM EMP
            WHERE SALARY = 50000;
        */
        else if (
            tokens[0] == "SELECT" &&
            command.find("WHERE") != string::npos)
        {
            string tableName =
                tokens[3];

            string columnName =
                tokens[5];

            string value =
                tokens[7];

            if (
                !value.empty() &&
                value.back() == ';')
            {
                value.pop_back();
            }

            int columnIndex =
                schemaManager
                    .getColumnIndex(
                        tableName,
                        columnName);

            if(columnIndex == -1)
            {
                cout
                << "Column not found"
                << endl;

                continue;
            }

            executor.selectWhere(
                tableName,
                columnIndex,
                value);
        }

        /*
            UPDATE EMP
            SET SALARY = 60000
            WHERE ID = 1;
        */
        else if (
            tokens[0] == "UPDATE")
        {
            string tableName =
                tokens[1];

            string updateColumn =
                tokens[3];

            string newValue =
                tokens[5];

            string searchColumn =
                tokens[7];

            string searchValue =
                tokens[9];

            if (
                !searchValue.empty() &&
                searchValue.back() == ';')
            {
                searchValue.pop_back();
            }

            int updateIndex =
                schemaManager
                    .getColumnIndex(
                        tableName,
                        updateColumn);

            int searchIndex =
                schemaManager
                    .getColumnIndex(
                        tableName,
                        searchColumn);

            if(searchIndex == -1)
            {
                cout
                << "Column not found"
                << endl;

                continue;
            }

            executor.updateWhere(
                tableName,
                searchIndex,
                searchValue,
                updateIndex,
                newValue);

            cout
                << "Record Updated"
                << endl;
        }

        /*
            DELETE FROM EMP
            WHERE ID = 1;
        */
        else if (
            tokens[0] == "DELETE")
        {
            string tableName =
                tokens[2];

            string columnName =
                tokens[4];

            string value =
                tokens[6];

            if (
                !value.empty() &&
                value.back() == ';')
            {
                value.pop_back();
            }

            int columnIndex =
                schemaManager
                    .getColumnIndex(
                        tableName,
                        columnName);

            if(columnIndex == -1)
            {
                cout
                << "Column not found"
                << endl;

                continue;
            }

            executor.deleteWhere(
                tableName,
                columnIndex,
                value);

            cout
                << "Record Deleted"
                << endl;
        }

        else
        {
            cout
                << "Invalid Query"
                << endl;
        }
    }

    return 0;
}