#pragma once

#include <vector>
#include <string>

using namespace std;

class Parser
{
public:
    vector<string>tokenize(const string& query);
};