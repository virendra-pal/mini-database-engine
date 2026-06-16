#pragma once

#include <string>
#include <vector>

using namespace std;

class Utility
{
public:
    static vector<string> split(
        const string& str,
        char delimiter
    );

    static string trim(
        const string& str
    );

    bool isInteger(
        const string& value
    );
};