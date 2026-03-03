#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Function to return precedence of operators
int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 0;
}

// Infix to Postfix
string infixToPostfix(string infix) {
    stack<char> st;
    string postfix = "";

    for(char ch : infix) {
        if((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
            // Operand
            postfix += ch;
        } else if(ch == '(') {
            st.push(ch);
        } else if(ch == ')') {
            while(!st.empty() && st.top() != '(') {
                postfix += st.top(); st.pop();
            }
            if(!st.empty()) st.pop(); // remove '('
        } else {
            // Operator
            while(!st.empty() && precedence(st.top()) >= precedence(ch)) {
                postfix += st.top(); st.pop();
            }
            st.push(ch);
        }
    }

    while(!st.empty()) {
        postfix += st.top(); st.pop();
    }

    return postfix;
}

// Postfix to Prefix
string postfixToPrefix(string postfix) {
    stack<string> st;

    for(char ch : postfix) {
        if((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
            st.push(string(1, ch));
        } else {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();
            string expr = ch + op1 + op2;
            st.push(expr);
        }
    }

    return st.top();
}

int main() {
    string infix;
    cout << "Enter infix expression (e.g., (A+B)*(C-D)): ";
    cin >> infix;

    string postfix = infixToPostfix(infix);
    string prefix = postfixToPrefix(postfix);

    cout << "Postfix: " << postfix << endl;
    cout << "Prefix: " << prefix << endl;

    return 0;
}