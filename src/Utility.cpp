#include "../include/Utility.h"

#include <sstream>
#include <cctype>

using namespace std;

bool Utility::isInteger(
    const std::string& value
)
{
    if(value.empty())
    {
        return false;
    }

    for(char ch : value)
    {
        if(!isdigit(ch))
        {
            return false;
        }
    }

    return true;
}

vector<string> Utility::split(
    const string& str,
    char delimiter
)
{
    vector<string> tokens;

    string token;

    stringstream ss(str);

    while(
        getline(
            ss,
            token,
            delimiter
        )
    )
    {
        tokens.push_back(
            trim(token)
        );
    }

    return tokens;
}

string Utility::trim(
    const string& str
)
{
    int start = 0;

    while(
        start < str.size() &&
        isspace(str[start])
    )
    {
        start++;
    }

    int end = str.size();

    while(
        end > start &&
        isspace(str[end - 1])
    )
    {
        end--;
    }

    return str.substr(
        start,
        end - start
    );
}