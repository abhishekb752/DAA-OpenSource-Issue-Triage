#include <iostream>
#include <vector>
#include "../include/developer.h"
#include "../include/mergeSort.h"

using namespace std;

vector<assignment> greedyAssign(
    const vector<issue>& issues,
    vector<developer>& developers
) {

    vector<assignment> results;
    vector<issue> sortedIssues = issues;

    // Sort issues by priority (High to Low)
    if (!sortedIssues.empty()) {
        mergeSort(sortedIssues, 0, sortedIssues.size() - 1, 2);
    }

    for (const issue& currentIssue : sortedIssues) {

        // Skip resolved issues
        if (currentIssue.getStatus() == "Resolved") continue;

        int bestDeveloper = -1;

        // Find eligible developer with lowest workload
        for (int i = 0; i < developers.size(); i++) {

            if (developers[i].skill != currentIssue.getModule()) continue;

            if (developers[i].workload >= developers[i].capacity) continue;

            if (bestDeveloper == -1 || developers[i].workload < developers[bestDeveloper].workload) bestDeveloper = i;
            
        }

        // Assign issue if eligible developer exists
        if (bestDeveloper != -1) {

            developers[bestDeveloper].workload++;

            results.push_back({
                currentIssue.getID(),
                developers[bestDeveloper].id,
                developers[bestDeveloper].name
            });
        }
    }

    return results;
}
