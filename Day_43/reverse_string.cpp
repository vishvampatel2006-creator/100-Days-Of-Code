#include <iostream>
#include <stack>
#include <string>
using namespace std;

string reverseWithStack(const string& s) {
    stack<char> st;
    for (char c : s) st.push(c);

    string res;
    while (!st.empty()) {
        res.push_back(st.top());
        st.pop();
    }
    return res;
}

int main() {
    string s = "GSFC_University";
    cout << "Original: " << s << "\n";
    cout << "Reversed: " << reverseWithStack(s) << "\n";
    return 0;
}