#include <iostream>
#include "../include/issue.h"
using namespace std;

issue::issue(int id, string title, int priority, string status, string module){
    this->id = id;
    this->title = title;
    this->priority = priority;
    this->status = status;
    this->module = module;
}

void issue:: displayIssue() const{
    cout << "\n\n========== ISSUE DETAILS ==========\n\n";
    cout << "Issue ID: "<< id;cout << "\nTitle: "<< title << "\n";cout << "Priority: "<< priority;cout << "\nStatus: "<<status << "\nModule: " << module << "\n";;
    cout << "===================================\n\n"; 
}

int issue::getID() const{ return id; }

string issue::getTitle() const{ return title; }

int issue::getPriority() const{ return priority; }

string issue::getStatus() const{ return status; }

string issue::getModule() const { return module; }