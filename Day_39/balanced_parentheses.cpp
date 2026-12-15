/*
 * Day 39: Balanced Parentheses Check using Stack
 * Topic: Data Structures & Algorithms (Stack Applications)
 * Time Complexity: O(n)
 * Space Complexity: O(n)
 */

#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isBalanced(string expr) {
    stack<char> s;
    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty()) return false;
            char top = s.top();
            if ((ch == ')' && top == '(') ||
                (ch == '}' && top == '{') ||
                (ch == ']' && top == '[')) {
                s.pop();
            } else {
                return false;
            }
        }
    }
    return s.empty();
}

int main() {
    string test1 = "{[()]}";
    string test2 = "{[(])}";
    string test3 = "((a+b)*[c-d])";

    cout << test1 << " -> " << (isBalanced(test1) ? "Balanced" : "Not Balanced") << endl;
    cout << test2 << " -> " << (isBalanced(test2) ? "Balanced" : "Not Balanced") << endl;
    cout << test3 << " -> " << (isBalanced(test3) ? "Balanced" : "Not Balanced") << endl;

    return 0;
}