#pragma once
#include "issueManager.h"

class issueMenu {
private:
    issueManager& manager;

public:
    explicit issueMenu(issueManager& manager);
    void run();
};