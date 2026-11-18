#pragma once
#include <string>
using namespace std;

class inputHandler {
public:
    static int readInt(const string& prompt);
    static string readText(const string& prompt);
    static int readPriority();
    static string readStatus();
};