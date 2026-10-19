#include <iostream>
#include <vector>
#include "../include/issueManager.h"
using namespace std;

bool issueManager::addIssue(const issue& newIssue){
    if (issueExists(newIssue.getID())) return false;
    else{
        issues.push_back(newIssue);
        return true;
    }
}

bool issueManager::issueExists(int id)const{
    
    for (int i = 0; i < issues.size(); i++) if (issues[i].getID() == id) return true;
    
    return false;
}

void issueManager::displayIssues()const{
    if (issues.empty()) cout<< "No issues Available\n";
    else for (int i = 0; i < issues.size(); i++) issues[i].displayIssue();
    
}
