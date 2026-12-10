#include "reservation.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>

using namespace std;

vector<string> Airplane::availableSeats() const {
    vector<string> available;

    for (int row = 1; row <= 5; ++row) {
        for (char column = 'A'; column <= 'D'; ++column) {
            string seat = to_string(row) + column;
            bool occupied = false;

            for (const Reservation& reservation : reservations) {
                if (find(reservation.seats.begin(),
                         reservation.seats.end(), seat)
                    != reservation.seats.end()) {
                    occupied = true;
                    break;
                }
            }

            if (!occupied) {
                available.push_back(seat);
            }
        }
    }

    return available;
}

vector<Reservation> Airplane::getReservations() const {
    return reservations;
}

vector<Reservation> Airplane::search(const string& name) const {
    vector<Reservation> matches;

    for (const Reservation& reservation : reservations) {
        if (reservation.name == name) {
            matches.push_back(reservation);
        }
    }

    return matches;
}

bool Airplane::add(const string& name,
                   const string& phone,
                   int partySize) {
    if (name.find_first_not_of(" \t\r\n") == string::npos ||
        phone.find_first_not_of(" \t\r\n") == string::npos ||
        partySize < 1) {
        return false;
    }

    // Use unique contact names to make cancellation unambiguous.
    if (!search(name).empty()) {
        return false;
    }

    vector<string> available = availableSeats();

    if (partySize > static_cast<int>(available.size())) {
        return false;
    }

    Reservation reservation{name, phone, partySize, {}};

    for (int i = 0; i < partySize; ++i) {
        reservation.seats.push_back(available[i]);
    }

    reservations.push_back(reservation);
    return true;
}

bool Airplane::cancel(const string& name) {
    for (size_t i = 0; i < reservations.size(); ++i) {
        if (reservations[i].name == name) {
            reservations.erase(reservations.begin() + i);
            return true;
        }
    }

    return false;
}

bool Airplane::save(const string& filename) const {
    ofstream output(filename);

    if (!output) {
        return false;
    }

    output << reservations.size() << '\n';

    for (const Reservation& reservation : reservations) {
        output << quoted(reservation.name) << ' '
               << quoted(reservation.phone) << ' '
               << reservation.partySize;

        for (const string& seat : reservation.seats) {
            output << ' ' << seat;
        }

        output << '\n';
    }

    output.close();
    return !output.fail();
}

bool Airplane::load(const string& filename) {
    ifstream input(filename);
    int count;

    if (!(input >> count) || count < 0 || count > 20) {
        return false;
    }

    // Validate a temporary airplane before replacing existing data.
    Airplane loaded;

    for (int i = 0; i < count; ++i) {
        string name, phone;
        int partySize;

        if (!(input >> quoted(name) >> quoted(phone) >> partySize)) {
            return false;
        }

        vector<string> available = loaded.availableSeats();
        vector<string> assigned;

        if (!loaded.add(name, phone, partySize)) {
            return false;
        }

        for (int j = 0; j < partySize; ++j) {
            string seat;

            if (!(input >> seat)) {
                return false;
            }

            auto position = find(available.begin(), available.end(), seat);

            if (position == available.end()) {
                return false;
            }

            assigned.push_back(seat);
            available.erase(position);
        }

        loaded.reservations.back().seats = assigned;
    }

    input >> ws;

    if (!input.eof()) {
        return false;
    }

    reservations = loaded.reservations;
    return true;
}