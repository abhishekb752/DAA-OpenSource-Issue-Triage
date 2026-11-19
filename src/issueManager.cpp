#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "../include/issueManager.h"

using namespace std;

bool issueManager::addIssue(const issue& newIssue) {

    if (newIssue.getID() <= 0) return false;
    if (newIssue.getPriority() < 1 || newIssue.getPriority() > 3) return false;
    if (issueExists(newIssue.getID())) return false;

    issues.push_back(newIssue);

    return true;
}


bool issueManager::issueExists(int id) const {

    for (size_t i = 0; i < issues.size(); i++) if (issues[i].getID() == id) return true;

    return false;
}

void issueManager::displayIssues() const {

    if (issues.empty()) {
        cout << "No issues Available\n";
        return;
    }

    size_t limit = min(issues.size(), MAX_DISPLAY_ISSUES);
    for (size_t i = 0; i < limit; i++) issues[i].displayIssue();
    
}

void issueManager::displayIssues(const vector<issue>& list) const {

    if (list.empty()) {
        cout << "No issues Available\n";
        return;
    }

    size_t limit = min(list.size(), MAX_DISPLAY_ISSUES);

    for (size_t i = 0; i < limit; i++)
        list[i].displayIssue();
}

bool issueManager::loadFromCSV(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Could not open file.\n";
        return false;
    }

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {

        string idText, title, priorityText, status, module;

        stringstream ss(line);

        getline(ss, idText, ',');
        getline(ss, title, ',');
        getline(ss, priorityText, ',');
        getline(ss, status, ',');

        // Read module if available
        if (!getline(ss, module) || module.empty()) module = "Unspecified";
        

        try {
            int id = stoi(idText);
            int priority = stoi(priorityText);

            issue newIssue(id, title, priority, status, module);

            addIssue(newIssue);
        }
        catch (...) {
            cout << "Skipping invalid issue in CSV.\n";
        }
    }

    return true;
}

bool issueManager::saveToCSV(const string& filename) const {

    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "id,title,priority,status,module\n";

    for (const issue& i : issues) {

        file << i.getID() << ","
             << i.getTitle() << ","
             << i.getPriority() << ","
             << i.getStatus() << ","
             << i.getModule() << "\n";
    }

    return file.good();
}

vector<issue> issueManager::getIssues() const{ return issues;}

void issueManager::setIssues(const vector<issue>& newIssues) {issues = newIssues;}