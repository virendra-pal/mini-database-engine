#include "../include/Parser.h"

#include <sstream>

using namespace std;

vector<string>Parser::tokenize(
        const string& query)
{
    vector<string> tokens;

    string word;

    stringstream ss(query);

    while(ss >> word)
    {
        tokens.push_back(word);
    }

    return tokens;
}