// include/QueryExecutor.h

#pragma once

#include <string>

class QueryExecutor
{
public:

    /*
        SELECT * FROM table
        WHERE column=value
    */
    void selectWhere(
        const std::string& tableName,
        int columnIndex,
        const std::string& value
    );

    /*
        UPDATE table
        SET column=value
        WHERE column=value
    */
    void updateWhere(
        const std::string& tableName,
        int searchColumn,
        const std::string& searchValue,
        int updateColumn,
        const std::string& newValue
    );

    /*
        DELETE FROM table
        WHERE column=value
    */
    void deleteWhere(
        const std::string& tableName,
        int columnIndex,
        const std::string& value
    );

    /*
        SELECT * FROM table
        ORDER BY column
    */
    void orderBy(
        const std::string& tableName,
        int columnIndex
    );
};