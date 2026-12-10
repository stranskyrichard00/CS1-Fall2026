#ifndef RESERVATION_HPP
#define RESERVATION_HPP

#include <string>
#include <vector>

using namespace std;

struct Reservation {
    string name;
    string phone;
    int partySize;
    vector<string> seats;
};

class Airplane {
private:
    vector<Reservation> reservations;

public:
    vector<string> availableSeats() const;
    vector<Reservation> getReservations() const;
    vector<Reservation> search(const string& name) const;

    bool add(const string& name, const string& phone, int partySize);
    bool cancel(const string& name);
    bool save(const string& filename) const;
    bool load(const string& filename);
};

#endif