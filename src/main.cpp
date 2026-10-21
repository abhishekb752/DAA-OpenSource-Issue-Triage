#include <iostream>
#include <string>
#include "../include/issueManager.h"
#include "../include/inputHandler.h"
#include "../include/mergeSort.h"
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

                issue newIssue(id, title, priority, status);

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

        case 4: {vector<issue> sortedIssues = manager.getIssues();

            if (sortedIssues.empty()) {
                cout << "No issues available to sort.\n";
                break;
            }

            cout << "\n========== SORT ISSUES ==========\n\n";
            cout << "1. Sort by Issue ID (Ascending)\n";
            cout << "2. Sort by Priority (High to Low)\n";
            cout << "0. Back\n";

            int sortChoice = inputHandler::readInt("Enter choice: ");

            if (sortChoice == 0)
                break;

            if (sortChoice != 1 && sortChoice != 2) {
                cout << "Invalid choice.\n";
                break;
            }

            mergeSort(sortedIssues,0,sortedIssues.size() - 1,sortChoice);

            manager.displayIssues(sortedIssues);
            cout << "\nApply this order to the stored issues?\n";
            cout << "1. Yes\n";
            cout << "2. No\n";

            int confirm = inputHandler::readInt("Enter choice: ");

            if (confirm == 1) {
                manager.setIssues(sortedIssues);

                if (manager.saveToCSV("data/issues.csv")) {
                    cout << "Sorted order applied and saved successfully.\n";
                }
                else {
                    cout << "Order applied in memory, but saving failed.\n";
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
        case 5: cout<<"5\n"; break;
        case 6: cout<<"6\n"; break;
        case 7: cout<<"7\n"; break;
        case 8: cout<<"8\n"; break;
        case 9: cout<<"9\n"; break;
        case 0: cout<<"Thanks for trying this project out!"; break;
        default: cout<<"Inavild Input\n"; break;
    }
    }while (x!=0);
    
}
