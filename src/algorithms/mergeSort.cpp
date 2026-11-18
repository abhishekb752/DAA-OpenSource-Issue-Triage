#include <iostream>
#include <vector>
#include "../../include/mergeSort.h"
#include "../../include/issueManager.h"

using namespace std;

void Merge(vector<issue>& arr, int low, int mid, int high, int sortBy) {

    int p1 = low;
    int p2 = mid + 1;

    vector<issue> arr2;

    while (p1 <= mid && p2 <= high) {

        bool takeLeft;

        if (sortBy == 1) takeLeft = arr[p1].getID() <= arr[p2].getID();
        else if (sortBy == 2) takeLeft = arr[p1].getPriority() >= arr[p2].getPriority();
        
        if (takeLeft) {
            arr2.push_back(arr[p1]);
            p1++;
        }
        else {
            arr2.push_back(arr[p2]);
            p2++;
        }
    }

    while (p1 <= mid) {
        arr2.push_back(arr[p1]);
        p1++;
    }

    while (p2 <= high) {
        arr2.push_back(arr[p2]);
        p2++;
    }

    for (int i = low; i<=high; i++) arr[i] = arr2[i - low];
    
}


void mergeSort(vector<issue>& arr, int low, int high, int sortBy) {

    if (low >= high)return;

    int mid = (low+high)/2;

    mergeSort(arr, low, mid, sortBy);
    mergeSort(arr, mid + 1, high, sortBy);

    Merge(arr, low, mid, high,sortBy);
}