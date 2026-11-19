#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

#include "../include/issueManager.h"
#include "../include/inputHandler.h"
#include "../include/mergeSort.h"
#include "../include/quickSort.h"
#include "../include/benchmark.h"
#include "../include/developer.h"

using namespace std;

void issueMenu(issueManager& manager){
        while (true) {

        cout << "\n========== ISSUE MANAGEMENT ==========\n\n";
        cout << "1. Add Issue\n";
        cout << "2. View All Issues\n";
        cout << "0. Back to Main Menu\n\n";

        int choice = inputHandler::readInt("Enter choice: ");

        switch (choice) {
            case 1: {
                int id = inputHandler::readInt("Enter Issue ID: ");
                if (manager.issueExists(id)){
                    cout << "Issue ID Exists.\n";
                    break;
                }
                string title = inputHandler::readText("Enter Issue Title: ");
                int priority = inputHandler::readPriority();
                string status = inputHandler::readStatus();
                string module = inputHandler::readText("Enter Required Module: ");

                issue newIssue(id, title, priority, status,module);

                if (manager.addIssue(newIssue)){
                     manager.saveToCSV("data/issues.csv");
                     cout << "Issue added successfully.\n";    
                }            
                else cout << "Issue could not be added.\n";             

                break;
            }
            case 2: manager.displayIssues(); break;

            case 0: return;

            default: cout << "Invalid choice. Please enter 0, 1, or 2.\n";
        }
    }
}

int main() {
    int x;

    issueManager manager;
    manager.loadFromCSV("data/issues.csv");
    vector<developer> developers = {
        {1, "Aman", "Authentication", 3},
        {2, "Rahul", "Database", 3},
        {3, "Priya", "Frontend", 4},
        {4, "Neha", "Backend", 3},
        {5, "Rohan", "API", 3},
        {6, "Sneha", "Testing", 4},
        {7, "Arjun", "DevOps", 3}
    };

    do {
    cout << "====================================\n  OPEN SOURCE ISSUE TRIAGE SYSTEM\n====================================\n";
    cout << "   1. Issue Management\n   2. Developer Management\n   3. Search Issues\n   4. Sort Issues\n";
    cout << "   5. Assign Issues to Developers\n   6. Dependency Analysis\n   7. Release Planning\n   8. Algorithm Comparison\n   9. Performance Benchmarking\n   0. Exit\n\n";

    x = inputHandler::readInt("Enter your Choice: "); 

    switch (x){

        case 1:{ issueMenu(manager);
            break;}

        case 2: {
            break;
        }
        case 3: cout<<"3\n"; break;


        case 4: {
            vector<issue> sortedIssues = manager.getIssues();

            if (sortedIssues.empty()) {
                cout << "No issues available to sort.\n";
                break;
            }

            cout << "\n========== SORT ISSUES ==========\n\n";
            cout << "Select Algorithm:\n";
            cout << "1. Merge Sort\n";
            cout << "2. Quick Sort\n";
            cout << "0. Back\n\n";

            int algorithm = inputHandler::readInt("Enter choice: ");

            if (algorithm == 0) break;

            if (algorithm != 1 && algorithm != 2) {
                cout << "Invalid algorithm choice.\n";
                break;
            }

            cout << "\nSelect Criterion:\n";
            cout << "1. Issue ID (Ascending)\n";
            cout << "2. Priority (High to Low)\n";
            cout << "0. Back\n\n";

            int sortBy = inputHandler::readInt("Enter choice: ");

            if (sortBy == 0) break;

            if (sortBy != 1 && sortBy != 2) {
                cout << "Invalid sorting criterion.\n";
                break;
            }

            int high = sortedIssues.size() - 1;

            if (algorithm == 1) {
                mergeSort(sortedIssues, 0, high, sortBy);
                cout << "\nSorted using Merge Sort.\n";
            }
            else {
                quickSort(sortedIssues, 0, high, sortBy);
                cout << "\nSorted using Quick Sort.\n";
            }

            cout << "\n========== SORTED ISSUES ==========\n";
            manager.displayIssues(sortedIssues);

            cout << "\nApply this sorted order to stored issues?\n";
            cout << "1. Yes\n";
            cout << "2. No\n";

            int confirm = inputHandler::readInt("Enter choice: ");

            if (confirm == 1) {
                manager.setIssues(sortedIssues);

                if (manager.saveToCSV("data/issues.csv")) {
                    cout << "Sorted order applied and saved successfully.\n";
                }
                else {
                    cout << "Order applied in memory, but CSV saving failed.\n";
                }
            }
            else if (confirm == 2) {
                cout << "Original order preserved.\n";
            }
            else {
                cout << "Invalid choice. Original order preserved.\n";
            }

            break;
        }


        case 5: {
            vector<issue> allIssues = manager.getIssues();

            if (allIssues.empty()) {
                cout << "No issues available for assignment.\n";
                break;
            }

            // Fresh developer list for each run
            vector<developer> availableDevelopers = developers;

            vector<assignment> results = greedyAssign(allIssues, availableDevelopers);

            cout << "\n========== GREEDY ASSIGNMENT ==========\n";

            int limit = min((int)results.size(), 7);

            for (int i = 0; i < limit; i++) {
                cout << "Issue " << results[i].issueID
                    << " -> " << results[i].developerName
                    << " (Developer ID: " << results[i].developerID << ")\n";
            }

            cout << "\nAssigned Issues (First " << limit << "):\n";

            cout << "\nTotal Assigned: " << results.size() << "\n";

            // Count unresolved issues
            int unresolved = 0;

            for (const issue& i : allIssues) if (i.getStatus() == "Unresolved") unresolved++;
            

            cout << "Total Unresolved: " << unresolved << "\n";
            cout << "Total Unassigned: " << unresolved - results.size() << "\n";

            cout << "\nDeveloper Workload:\n";

            for (const developer& d : availableDevelopers) cout << d.name << " (" << d.skill << "): " << d.workload << "/" << d.capacity << "\n";
            

            break;
        }

        case 6: cout<<"6\n"; break;
        case 7: cout<<"7\n"; break;
        case 8: cout<<"8\n"; break;
        case 9: {
            benchmarkSorting();
            break;
        }
        case 0: cout<<"Thanks for trying this project out!"; break;
        default: cout<<"Inavild Input\n"; break;
    }
    }while (x!=0);
    
}
