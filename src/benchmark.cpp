
#include <iostream>
#include <chrono>
#include <random>
#include <algorithm>

#include "../include/benchmark.h"
#include "../include/issue.h"
#include "../include/mergeSort.h"
#include "../include/quickSort.h"

using namespace std;

void benchmarkSorting() {

    int sizes[] = {1000, 10000, 100000, 1000000, 10000000};

    cout << "\n========== SORTING BENCHMARK ==========\n";
    cout << "Merge Sort vs Quick Sort\n\n";

    for (int n : sizes) {

        // 1. Generate IDs
        vector<int> ids;
========== SORTING BENCHMARK ==========
Merge Sort vs Quick Sort

Dataset Size: 1000
Merge Sort: 4.64132 ms | PASS
Quick Sort: 4.94762 ms | PASS

Dataset Size: 10000
Merge Sort: 44.5451 ms | PASS
Quick Sort: 24.5063 ms | PASS

Dataset Size: 100000
Merge Sort: 470.471 ms | PASS
Quick Sort: 312.369 ms | PASS

Dataset Size: 1000000
Merge Sort: 5109.85 ms | PASS
Quick Sort: 4034.6 ms | PASS

Dataset Size: 10000000
Merge Sort: 76240.6 ms | PASS
Quick Sort: 48157.2 ms | PASS
        for (int i = 1; i <= n; i++) ids.push_back(i);
        

        // 2. Randomize IDs
        mt19937 rng(42);
        shuffle(ids.begin(), ids.end(), rng);

        // 3. Create issue objects
        vector<issue> original;

        for (int id : ids) {
            original.emplace_back(
                id, "Test Issue", id % 3 + 1, "Unresolved"
            );
        }

        // 4. Create identical copies
        vector<issue> mergeData = original;
        vector<issue> quickData = original;

        // 5. Benchmark Merge Sort
        auto start = chrono::steady_clock::now();

        mergeSort(mergeData, 0, n - 1, 1);

        auto end = chrono::steady_clock::now();

        double mergeTime =
            chrono::duration<double, milli>(end - start).count();

        // 6. Benchmark Quick Sort
        start = chrono::steady_clock::now();

        quickSort(quickData, 0, n - 1, 1);

        end = chrono::steady_clock::now();

        double quickTime =
            chrono::duration<double, milli>(end - start).count();

        // 7. Check correctness
        bool mergeCorrect = true;
        bool quickCorrect = true;

        for (int i = 1; i < n; i++) {

            if (mergeData[i - 1].getID() > mergeData[i].getID())
                mergeCorrect = false;

            if (quickData[i - 1].getID() > quickData[i].getID())
                quickCorrect = false;
        }

        // 8. Display results
        cout << "Dataset Size: " << n << "\n";

        cout << "Merge Sort: " << mergeTime << " ms"
             << " | " << (mergeCorrect ? "PASS" : "FAIL") << "\n";

        cout << "Quick Sort: " << quickTime << " ms"
             << " | " << (quickCorrect ? "PASS" : "FAIL") << "\n\n";
    }
}
