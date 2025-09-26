//
// Created by Steph on 9/23/2025.
//

#ifndef SHUNTING_YARD_ALGORITHM_H
#define SHUNTING_YARD_ALGORITHM_H
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>

template <typename T>
class Calculator {
private:
    std::vector<T> arr;

public:
    Calculator() {}


    // accessors
    int size() const { return arr.size(); }
    bool isEmpty() { return arr.empty(); }

    // modifiers
    void push(const T& elem) {
        arr.push_back(elem);
    }

    // remove the top element from the stack
    T& pop() {
        if (arr.empty()) {
            throw std::invalid_argument("Cant pop a empty stack.");
        }

        T& val = arr.back();
        arr.pop_back();
        return val;
    }

    // return a live (non-const) reference to the top element of the stack
    T& top() {
        if (arr.empty()) {
            throw std::invalid_argument("Empty Stack.");
        }

        return arr.back();
    }

    // return a constant reference to the top element of the stack
    const T& top() const {
        if (arr.empty()) {
            throw std::invalid_argument("Empty Stack.");
        }

        return arr.back();
    }

    std::string removeWS(const std::string& str) {
        std::string s;
        for (char c : str) {
            if (!isspace(c)) {
                s += c;
            }
        }

        return s;
    }

    int precedence(char op) {
        if (op == '+' || op == '-')
            return 1;
        if (op == '*' || op == '/')
            return 2;
        return 0;
    }

    std::string infixToPostfix(const std::string& infix) {
        Calculator<char> s;
        std::string result = removeWS(infix);
        std::string output;

        for (char c : result) {
            if (isdigit(c)) {
                output += c;
            }
            else if (c == '(') {
                s.push(c);
            }
            else if (c == ')') {
                while (s.top() != '(') {
                    output += s.top();
                    s.pop();
                }
                    s.pop();
            }
            else {
                while (!s.isEmpty()
                       && precedence(c)
                            <= precedence(s.top())) {
                    output += s.top();
                    s.pop();
                }
                s.push(c);
            }
        }

        while (!s.isEmpty()) {
            output += s.top();
            s.pop();
        }

        return output;
    }

    // this one is the shunting yard algorithm
    double evaluate(const std::string& str) {
        Calculator<int> st;

        std::string output = infixToPostfix(str);
        for (char c : output) {

            if (isdigit(c)) {

                st.push(c - '0');
            }
            else {
                int b = st.pop();
                int a = st.pop();

                if (c == '+') {
                    st.push(a + b);
                } else if (c == '*') {
                    st.push(a * b);
                } else if (c == '-') {
                    st.push(a - b);
                } else if (c == '/') {
                    st.push(a / b);
                }
            }
        }
        return st.top();
    }
};

#endif //SHUNTING_YARD_ALGORITHM_H
