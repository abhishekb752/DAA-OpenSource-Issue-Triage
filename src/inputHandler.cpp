#include <iostream>
#include <cctype>
#include "../include/inputHandler.h"
#include <sstream>
using namespace std;

int inputHandler::readInt(const string& msg) {
    string input;
    int value;
    char extra;

    while (true) {
        cout << msg;
        getline(cin >> ws, input);

        stringstream ss(input);

        if (!(ss >> value)) {
            cout << "Please enter a number.\n";
            continue;
        }

        if (ss >> extra) {
            cout << "Please enter only a number.\n";
            continue;
        }

        return value;
    }
}

string inputHandler::readText(const string& prompt){
    string text;

    while (true) {
        cout << prompt;
        getline(cin, text);

        bool onlySpaces = true;

        for (char c : text) {
            if (!isspace(c)) {
                onlySpaces = false;
                break;
            }
        }

        if (text.empty() || onlySpaces) {
            cout << "Input cannot be empty.\n";
            continue;
        }

        return text;
    }
}

int inputHandler::readPriority() {
    while (true) {
        int priority = readInt(
            "Enter Priority:\n"
            "1 -> Low\n"
            "2 -> Medium\n"
            "3 -> High\n"
            "Choice: "
        );

        if (priority >= 1 && priority <= 3) return priority;

        cout << "Invalid priority. Please enter 1, 2, or 3.\n";
    }
}

string inputHandler::readStatus() {
    while (true){
        string status = readText("Enter Status (Y -> Resolved, N -> Unresolved): ");

        if (status == "Y" || status == "y") return "Resolved";
        if (status == "N" || status == "n") return "Unresolved";
        
        cout << "Invalid status. Please enter Y or N.\n";
    }
}