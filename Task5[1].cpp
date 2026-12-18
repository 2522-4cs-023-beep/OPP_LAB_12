#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

class BookingError : public runtime_error {
public:
    BookingError(const string& msg) : runtime_error(msg) {}
};

class InvalidSeat : public BookingError {
public:
    InvalidSeat(int seat) : BookingError("Seat " + to_string(seat) + " does not exist") {}
};

class SeatTaken : public BookingError {
public:
    SeatTaken(int seat) : BookingError("Seat " + to_string(seat) + " is already booked") {}
};

class SoldOut : public BookingError {
public:
    SoldOut(const string& movie) : BookingError(movie + " is sold out") {}
};

class Cinema {
private:
    string movie;
    bool seats[5];
    int booked;

public:
    Cinema(string m) : movie(m), booked(0) {
        for (int i = 0; i < 5; i++) seats[i] = false;
    }

    int available() const {
        return 5 - booked;
    }

    int firstFree() const {
        for (int i = 0; i < 5; i++) {
            if (!seats[i]) return i + 1;
        }
        return -1;
    }

    void book(int seat) {
        if (booked == 5) {
            throw SoldOut(movie);
        }
        if (seat < 1 || seat > 5) {
            throw InvalidSeat(seat);
        }
        if (seats[seat - 1]) {
            throw SeatTaken(seat);
        }
        seats[seat - 1] = true;
        booked++;
        cout << "Booked seat " << seat << " (" << available() << " left)" << endl;
    }

    void cancel(int seat) {
        if (seat < 1 || seat > 5) {
            throw InvalidSeat(seat);
        }
        if (!seats[seat - 1]) {
            throw BookingError("Seat " + to_string(seat) + " is not booked");
        }
        seats[seat - 1] = false;
        booked--;
        cout << "Cancelled seat " << seat << " (" << available() << " left)" << endl;
    }
};

int main() {
    Cinema cinema("Space Journey");
    int requests[] = {2, 2, 7, 1, 3, 4, 5, 6};

    for (int i = 0; i < 8; i++) {
        try {
            cinema.book(requests[i]);
        }
        catch (const SeatTaken& e) {
            cout << e.what() << ". First free seat: " << cinema.firstFree() << endl;
        }
        catch (const InvalidSeat& e) {
            cout << e.what() << ". Seats are 1-5" << endl;
        }
        catch (const BookingError& e) {
            cout << "Booking error: " << e.what() << endl;
        }
    }

    for (int i = 0; i < 2; i++) {
        try {
            cinema.cancel(3);
        }
        catch (const BookingError& e) {
            cout << "Booking error: " << e.what() << endl;
        }
    }

    return 0;
}
