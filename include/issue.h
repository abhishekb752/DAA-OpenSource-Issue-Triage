#pragma once
#include <string>
using namespace std;

class issue{
    private:
        int id;
        string title;
        int priority;
        string status;

    public:
        issue(int id, string title, int priority, string status);
        void displayIssue() const;
        int getID() const;
        string getTitle() const;
        int getPriority() const;
        string getStatus() const;
};