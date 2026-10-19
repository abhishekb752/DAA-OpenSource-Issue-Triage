#include <iostream>
#include "../include/issueMenu.h"
#include "../include/inputHandler.h"

using namespace std;

issueMenu::issueMenu(issueManager& manager)
    : manager(manager) {}

void issueMenu::run() {
    while (true) {

        cout << "\n========== ISSUE MANAGEMENT ==========\n\n";
        cout << "1. Add Issue\n";
        cout << "2. View All Issues\n";
        cout << "0. Back to Main Menu\n\n";

        int choice = inputHandler::readInt("Enter choice: ");

        switch (choice) {
            case 1: {
                int id = inputHandler::readInt("Enter Issue ID: ");
                string title = inputHandler::readText("Enter Issue Title: ");
                int priority = inputHandler::readPriority();
                string status = inputHandler::readStatus();

                issue newIssue(id, title, priority, status);

                if (manager.addIssue(newIssue)) cout << "Issue added successfully.\n";                
                else cout << "Issue could not be added.\n";

                break;
            }
            case 2: manager.displayIssues(); break;

            case 0: return;

            default: cout << "Invalid choice. Please enter 0, 1, or 2.\n";
        }
    }
}