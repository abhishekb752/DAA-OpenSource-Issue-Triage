#pragma once

#include <string>
#include <vector>
#include "issue.h"

using namespace std;

struct developer {
    int id;
    string name;
    string skill;
    int capacity;
    int workload = 0;
};

struct assignment {
    int issueID;
    int developerID;
    string developerName;
};

vector<assignment> greedyAssign(
    const vector<issue>& issues,
    vector<developer>& developers
);