#pragma once
#include <vector>
#include "issue.h"
using namespace std;

constexpr size_t MAX_DISPLAY_ISSUES = 5;

class issueManager{
    private:
        vector<issue> issues;
    public:
        bool addIssue(const issue& newIssue );
        void displayIssues() const;
        void displayIssues(const vector<issue>& list) const;
        bool issueExists(int id) const;

        bool loadFromCSV(const string& filename);
        bool saveToCSV(const string& filename) const;
        void setIssues(const vector<issue>& newIssues);

        vector<issue> getIssues() const;
};