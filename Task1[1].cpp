#include <iostream>
#include <string>
using namespace std;

class Shelf {
public:
    string branch;
    int* qty;
    int items;

    Shelf(string b, int n) {
        branch = b;
        items = n;
        qty = new int[items];
        for (int i = 0; i < items; i++) {
            qty[i] = 20;
        }
    }

    Shelf(const Shelf& other) {
        branch = other.branch;
        items = other.items;
        qty = new int[items];
        for (int i = 0; i < items; i++) {
            qty[i] = other.qty[i];
        }
        cout << "Deep copy of " << branch << " made" << endl;
    }

    ~Shelf() {
        delete[] qty;
    }

    void sell(int item, int amount) {
        qty[item] -= amount;
    }

    void show() {
        cout << branch << ": ";
        for (int i = 0; i < items; i++) {
            cout << qty[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    Shelf lahore("Lahore", 3);
    Shelf karachi = lahore;

    karachi.branch = "Karachi";
    karachi.sell(0, 5);

    lahore.show();
    karachi.show();

    return 0;
}
