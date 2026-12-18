#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

template <typename T>
class SafeArray {
private:
    T* data;
    int size;

public:
    SafeArray(int n) {
        if (n <= 0) {
            throw invalid_argument("Size must be positive, got " + to_string(n));
        }
        size = n;
        data = new T[size];
    }

    SafeArray(const SafeArray& other) {
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    SafeArray& operator=(const SafeArray& other) {
        if (this == &other) {
            return *this;
        }
        delete[] data;
        size = other.size;
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        return *this;
    }

    ~SafeArray() {
        delete[] data;
    }

    T& operator[](int i) {
        if (i < 0 || i >= size) {
            throw out_of_range("Index " + to_string(i) + " is outside 0.." + to_string(size - 1));
        }
        return data[i];
    }

    int getSize() const {
        return size;
    }

    friend ostream& operator<<(ostream& out, const SafeArray<T>& arr) {
        out << "[ ";
        for (int i = 0; i < arr.size; i++) {
            out << arr.data[i] << " ";
        }
        out << "]";
        return out;
    }
};

template <typename T>
T total(SafeArray<T> arr) {
    T sum = arr[0];
    for (int i = 1; i < arr.getSize(); i++) {
        sum += arr[i];
    }
    return sum;
}

int main() {
    try {
        SafeArray<int> a(3);
        a[0] = 10; a[1] = 20; a[2] = 30;

        SafeArray<int> b = a;
        b[0] = 99;

        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
        cout << "total(a) = " << total(a) << endl;

        SafeArray<string> names(2);
        names[0] = "Ali";
        names[1] = "Sara";

        SafeArray<string> copy(1);
        copy = names;
        copy[1] = "Zara";

        cout << "names = " << names << endl;
        cout << "copy = " << copy << endl;

        cout << a[5] << endl;
    }
    catch (const out_of_range& e) {
        cout << "out_of_range: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "error: " << e.what() << endl;
    }

    try {
        SafeArray<double> bad(0);
    }
    catch (const invalid_argument& e) {
        cout << "invalid_argument: " << e.what() << endl;
    }

    return 0;
}
