#include <iostream>
#include <vector>
using namespace std;

int firstOccurrence(const vector<int>& arr, int target) {
    int low = 0, high = static_cast<int>(arr.size()) - 1, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            ans = mid;
            high = mid - 1;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int lastOccurrence(const vector<int>& arr, int target) {
    int low = 0, high = static_cast<int>(arr.size()) - 1, ans = -1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            ans = mid;
            low = mid + 1;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return ans;
}

int main() {
    vector<int> arr = {1, 2, 4, 4, 4, 5, 7, 9};
    int target = 4;

    int first = firstOccurrence(arr, target);
    int last = lastOccurrence(arr, target);
    int count = (first == -1) ? 0 : (last - first + 1);

    cout << "Target: " << target << "\n";
    cout << "First Index: " << first << "\n";
    cout << "Last Index: " << last << "\n";
    cout << "Frequency: " << count << "\n";
    return 0;
}
