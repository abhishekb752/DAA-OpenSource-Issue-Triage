
#include <vector>
#include <utility>
#include "../../include/quickSort.h"

using namespace std;

int partition(vector<issue>& arr, int low, int high, int sortBy) {

    issue pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++) {

        bool condition = false;

        if (sortBy == 1) {
            // ID
            condition = arr[j].getID() <= pivot.getID();
        }
        else if (sortBy == 2) {
            // Priority
            condition = arr[j].getPriority() >= pivot.getPriority();
        }

        if (condition) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}


void quickSort(vector<issue>& arr, int low, int high, int sortBy) {

    if (sortBy != 1 && sortBy != 2)
        return;

    if (low < high) {

        int p = partition(arr, low, high, sortBy);

        quickSort(arr, low, p - 1, sortBy);
        quickSort(arr, p + 1, high, sortBy);
    }
}
