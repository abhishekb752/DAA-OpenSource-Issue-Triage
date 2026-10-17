#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include "../include/issue.h"
using namespace std;

int main() {

    int x; 
    vector<issue> issues;
    do {
    cout << "====================================\n  OPEN SOURCE ISSUE TRIAGE SYSTEM\n====================================\n";
    cout << "   1. Issue Management\n   2. Developer Management\n   3. Search Issues\n   4. Prioritize Issues\n";
    cout << "   5. Assign Issues to Developers\n   6. Dependency Analysis\n   7. Release Planning\n   8. Algorithm Comparison\n   9. Performance Benchmarking\n   0. Exit\n\n";

    cout << "Enter Your Choice: "; cin >>  x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number.\n\n";
        continue;
    }
    
    int size = issues.size();

    switch (x){

        case 1:{ 
            int id, priority;
            string title, status; char done;

            cout <<"\n\nEnter issue ID: "; cin >> id; 
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Please enter a number.\n";
                    continue;
                }

                bool duplicate = false;
                for (int i = 0; i < size; i++) {
                    if (issues[i].getID() == id) {
                        duplicate = true;
                        break;
                    }
                }
                if (duplicate) {
                    cout << "Issue ID already exists.\n";
                    continue;
                }

            cout <<"Enter Issue: "; getline(cin >> ws, title);;
            
            cout <<"Enter Priority level: "; cin >>priority;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Please enter a number.\n";
                    continue;
                }
                if (priority <1 || priority>3){
                    cout << "1-> Low \n2->Medium\n3->High";
                    continue;
                } 

            cout <<"Enter Status of issue:"; cin>>done; 
            done = tolower(done);
            if ( done!='y' && done!='n'){
                cout <<"Status Possible: Y->Resolved   N->Unresolved\n\n";
                continue;
            }
            if (done == 'y') status = "Resolved";
            else if (done == 'n') status ="Unresolved";
            cout<<"\n\n";


            issue i(id,title,priority,status); 
            issues.push_back(i);
            break;
        }


        case 2: {
            for(int i = 0 ; i<size; i++) issues[i].displayIssue(); 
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
