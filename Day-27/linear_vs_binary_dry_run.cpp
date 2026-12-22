#include <iostream>
#include <vector>
using namespace std;

// Linear Search with dry-run trace
int linearSearchDryRun(const vector<int>& arr, int target) {
    cout << "\n--- LINEAR SEARCH DRY RUN (Target = " << target << ") ---\n";
    int comparisons = 0;

    for (int i = 0; i < (int)arr.size(); i++) {
        comparisons++;
        cout << "Step " << comparisons << ": index = " << i
             << ", arr[" << i << "] = " << arr[i];

        if (arr[i] == target) {
            cout << " -> MATCH FOUND at index " << i << "\n";
            cout << "Total comparisons: " << comparisons << "\n";
            return i;
        }
        cout << " -> no match\n";
    }

    cout << "Result: NOT FOUND after " << comparisons << " comparisons.\n";
    return -1;
}

// Binary Search with dry-run trace (requires sorted array)
int binarySearchDryRun(const vector<int>& arr, int target) {
    cout << "\n--- BINARY SEARCH DRY RUN (Target = " << target << ") ---\n";
    int low = 0;
    int high = (int)arr.size() - 1;
    int step = 0;

    while (low <= high) {
        step++;
        int mid = low + (high - low) / 2; // avoids overflow
        cout << "Step " << step << ": low = " << low
             << ", high = " << high
             << ", mid = " << mid
             << ", arr[mid] = " << arr[mid];

        if (arr[mid] == target) {
            cout << " -> MATCH FOUND at index " << mid << "\n";
            cout << "Total comparisons: " << step << "\n";
            return mid;
        } else if (arr[mid] < target) {
            cout << " < target -> move low to " << (mid + 1) << "\n";
            low = mid + 1;
        } else {
            cout << " > target -> move high to " << (mid - 1) << "\n";
            high = mid - 1;
        }
    }

    cout << "Result: NOT FOUND after " << step << " comparisons.\n";
    return -1;
}

int main() {
    // Sorted array so both algorithms can run on the same inputs
    vector<int> arr = {10, 22, 35, 47, 58, 69, 81, 94};
    int target = 69;

    cout << "Array: ";
    for (int i = 0; i < (int)arr.size(); i++) {
        cout << arr[i] << (i + 1 < (int)arr.size() ? " " : "");
    }
    cout << "\n";

    linearSearchDryRun(arr, target);
    binarySearchDryRun(arr, target);

    return 0;
}ss