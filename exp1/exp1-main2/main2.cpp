#include "Stack.h"
#include <iostream>
#include <cctype>
#include <cmath>
#include <cstring>

using namespace std;

// Get operator priority (higher value = higher priority)
int getPriority(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '(':
            return 0;  // Priority of '(' is 0 (handled specially)
        default:
            return -1; // Invalid operator
    }
}

// Check if character is a valid operator
bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// Calculate result of two operands and one operator
double calculate(double num1, double num2, char op) {
    switch (op) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (fabs(num2) < 1e-6) {  // Avoid division by zero
                throw "Division by zero error";
            }
            return num1 / num2;
        default:
            throw "Invalid operator";
    }
}

// Parse expression string and return calculation result (or throw error)
double calculateExpression(const char* expr) {
    Stack<double> numStack;    // Stack for operands
    Stack<char> opStack;       // Stack for operators
    int len = strlen(expr);
    int i = 0;

    while (i < len) {
        // Skip whitespace
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        // Case 1: Character is a digit (or decimal point)
        if (isdigit(expr[i]) || expr[i] == '.') {
            double num = 0.0;
            int decimalCount = 0;  // Count digits after decimal point
            double decimalFactor = 1.0;

            // Parse integer part
            while (i < len && isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }

            // Parse decimal part (if exists)
            if (i < len && expr[i] == '.') {
                i++;
                while (i < len && isdigit(expr[i])) {
                    decimalCount++;
                    decimalFactor = pow(10, decimalCount);
                    num += (expr[i] - '0') / decimalFactor;
                    i++;
                }
                // Invalid decimal (e.g., ".5" or "5.") is allowed (handled as valid)
            }

            numStack.push(num);
        }
        // Case 2: Character is '(' (push to operator stack directly)
        else if (expr[i] == '(') {
            opStack.push(expr[i]);
            i++;
        }
        // Case 3: Character is ')' (calculate until '(' is found)
        else if (expr[i] == ')') {
            // Calculate until '(' is at the top of operator stack
            while (!opStack.empty() && opStack.top() != '(') {
                if (numStack.size() < 2) {
                    throw "Invalid expression (insufficient operands)";
                }
                double num2 = numStack.pop();
                double num1 = numStack.pop();
                char op = opStack.pop();
                double res = calculate(num1, num2, op);
                numStack.push(res);
            }

            if (opStack.empty()) {
                throw "Mismatched parentheses (no '(' found)";
            }
            opStack.pop();  // Remove '(' from operator stack
            i++;
        }
        // Case 4: Character is an operator
        else if (isOperator(expr[i])) {
            // Handle unary minus (e.g., "-3" or "( -5 + 2 )")
            if (expr[i] == '-' && (i == 0 || expr[i-1] == '(' || isOperator(expr[i-1]))) {
                numStack.push(0.0);  // Push 0 to convert unary minus to binary minus (0 - num)
            }

            // Pop operators with higher/equal priority and calculate first
            while (!opStack.empty() && getPriority(opStack.top()) >= getPriority(expr[i])) {
                if (numStack.size() < 2) {
                    throw "Invalid expression (insufficient operands)";
                }
                double num2 = numStack.pop();
                double num1 = numStack.pop();
                char op = opStack.pop();
                double res = calculate(num1, num2, op);
                numStack.push(res);
            }

            opStack.push(expr[i]);
            i++;
        }
        // Case 5: Invalid character
        else {
            throw "Invalid character in expression";
        }
    }

    // Calculate remaining operators in stack
    while (!opStack.empty()) {
        if (numStack.size() < 2) {
            throw "Invalid expression (insufficient operands)";
        }
        double num2 = numStack.pop();
        double num1 = numStack.pop();
        char op = opStack.pop();
        double res = calculate(num1, num2, op);
        numStack.push(res);
    }

    // Final check: only one number left in number stack
    if (numStack.size() != 1) {
        throw "Invalid expression (extra operands)";
    }

    return numStack.pop();
}

// Test case wrapper (print expression, result or error)
void testCalculator(const char* expr) {
    cout << "Testing expression: \"" << expr << "\"" << endl;
    try {
        double result = calculateExpression(expr);
        printf("Result: %.6f\n", result);
    } catch (const char* err) {
        cout << "Error: " << err << endl;
    }
    cout << "----------------------------------------" << endl;
}

int main() {
    cout << "=== Experiment 2: Stack-Based String Calculator ===" << endl << endl;

    // Test Case 1: Basic operations (+, -, *, /)
    testCalculator("3 + 5 * 2 - 8 / 4");  // Expected: 3 + 10 - 2 = 11
    // Test Case 2: Parentheses
    testCalculator("( 3 + 5 ) * 2 - 8 / ( 4 - 2 )");  // Expected: 16 - 4 = 12
    // Test Case 3: Decimal numbers
    testCalculator("2.5 + 3.7 * 1.2");  // Expected: 2.5 + 4.44 = 6.94
    // Test Case 4: Unary minus
    testCalculator("-3 + 5 * (-2 + 6)");  // Expected: -3 + 20 = 17
    // Test Case 5: Division by zero (error)
    testCalculator("10 / ( 5 - 5 )");  // Expected: Division by zero error
    // Test Case 6: Mismatched parentheses (error)
    testCalculator("( 3 + 5 * 2 ");  // Expected: Mismatched parentheses error
    // Test Case 7: Invalid character (error)
    testCalculator("3 + a * 5");  // Expected: Invalid character error
    // Test Case 8: Complex valid expression
    testCalculator("( 10 - 2.5 ) / 2.5 * ( 3 + 1.5 )");  // Expected: 3 * 4.5 = 13.5

    cout << endl << "=== All Test Cases Completed ===" << endl;
    return 0;
}