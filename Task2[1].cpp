#include <iostream>
#include <string>
using namespace std;

class Playlist {
private:
    string name;
    string* songs;
    int count;
    int capacity;

public:
    Playlist(string n, int cap) {
        name = n;
        capacity = cap;
        count = 0;
        songs = new string[capacity];
    }

    Playlist(const Playlist& other) {
        name = other.name;
        capacity = other.capacity;
        count = other.count;
        songs = new string[capacity];
        for (int i = 0; i < count; i++) {
            songs[i] = other.songs[i];
        }
        cout << "[copy constructor: " << name << "]" << endl;
    }

    Playlist& operator=(const Playlist& other) {
        if (this == &other) {
            cout << "[self-assignment ignored]" << endl;
            return *this;
        }
        delete[] songs;
        name = other.name;
        capacity = other.capacity;
        count = other.count;
        songs = new string[capacity];
        for (int i = 0; i < count; i++) {
            songs[i] = other.songs[i];
        }
        cout << "[copy assignment: " << name << "]" << endl;
        return *this;
    }

    ~Playlist() {
        delete[] songs;
    }

    void add(string song) {
        if (count >= capacity) {
            cout << "Playlist " << name << " is full" << endl;
            return;
        }
        songs[count++] = song;
    }

    void setName(string n) {
        name = n;
    }

    void show() const {
        cout << name << " (" << count << "): ";
        for (int i = 0; i < count; i++) {
            cout << songs[i];
            if (i < count - 1) cout << ", ";
        }
        cout << endl;
    }
};

void showByValue(Playlist p) {
    p.show();
}

void showByReference(const Playlist& p) {
    p.show();
}

int main() {
    Playlist study("Study", 4);
    study.add("Rain");
    study.add("Focus");
    study.add("Calm");

    Playlist gym = study;
    gym.setName("Gym");
    gym.add("Power");

    Playlist party("Party", 2);
    party = study;
    party.setName("Party");
    party.add("Dance");

    party = party;

    study.show();
    gym.show();
    party.show();

    cout << "By value:" << endl;
    showByValue(study);

    cout << "By reference:" << endl;
    showByReference(study);

    return 0;
}
