#include <iostream>
#include <stack>
#include <string>

using namespace std;

string reverseWithStack(const string& input) {
    stack<char> st;
    for (char ch : input) {
        st.push(ch);
    }

    string reversed;
    reversed.reserve(input.size());
    while (!st.empty()) {
        reversed.push_back(st.top());
        st.pop();
    }
    return reversed;
}

int main() {
    string text;
    cout << "Enter string: ";
    getline(cin, text);
    cout << "Reversed: " << reverseWithStack(text) << "\n";
    return 0;
}