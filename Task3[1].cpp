#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

double calculate(double a, char op, double b) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if (b == 0) {
                throw runtime_error("Division by zero");
            }
            return a / b;
        default:
            throw invalid_argument(string("Unknown operator '") + op + "'");
    }
}

int main() {
    double left[6]  = {8,   9,   5,   4,   6,   7};
    char ops[6]     = {'+', '/', '/', 'x', '-', '*'};
    double right[6] = {2,   3,   0,   2,   10,  3};

    int succeeded = 0, failed = 0;

    for (int i = 0; i < 6; i++) {
        cout << left[i] << " " << ops[i] << " " << right[i] << " = ";
        try {
            double result = calculate(left[i], ops[i], right[i]);
            cout << result << endl;
            succeeded++;
        }
        catch (const runtime_error& e) {
            cout << "ERROR (math): " << e.what() << endl;
            failed++;
        }
        catch (const invalid_argument& e) {
            cout << "ERROR (input): " << e.what() << endl;
            failed++;
        }
    }

    cout << succeeded << " succeeded, " << failed << " failed" << endl;
    return 0;
}
