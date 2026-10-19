#pragma once
#include <vector>
#include "issue.h"
using namespace std;

class issueManager{
    private:
        vector<issue> issues;
    public:
        bool addIssue(const issue& newIssue );
        void displayIssues() const;
        bool issueExists(int id) const;
};