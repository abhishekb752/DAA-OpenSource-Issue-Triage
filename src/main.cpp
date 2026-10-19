#include <iostream>
#include <string>
#include "../include/issueMenu.h"
#include "../include/issueManager.h"
#include "../include/inputHandler.h"
using namespace std;

int main() {
    int x;

    issueManager manager;
    issueMenu menu(manager);

    do {
    cout << "====================================\n  OPEN SOURCE ISSUE TRIAGE SYSTEM\n====================================\n";
    cout << "   1. Issue Management\n   2. Developer Management\n   3. Search Issues\n   4. Prioritize Issues\n";
    cout << "   5. Assign Issues to Developers\n   6. Dependency Analysis\n   7. Release Planning\n   8. Algorithm Comparison\n   9. Performance Benchmarking\n   0. Exit\n\n";

    x = inputHandler::readInt("Enter your Choice: "); 

    switch (x){

        case 1:{ 
            menu.run();
            break;}

        case 2: {
            break;
        }
        case 3: cout<<"3\n"; break;
        case 4: cout<<"4\n"; break;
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
