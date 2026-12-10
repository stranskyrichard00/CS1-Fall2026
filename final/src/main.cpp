#include "reservation.hpp"

#include <iostream>
#include <sstream>

using namespace std;

int readInteger(const string& prompt) {
    string line;
    int value;
    string extra;

    while (true) {
        cout << prompt;

        if (!getline(cin, line)) {
            return -1;
        }

        istringstream input(line);

        if ((input >> value) && !(input >> extra)) {
            return value;
        }

        cout << "Please enter a whole number.\n";
    }
}

string readText(const string& prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    return text;
}

void displayReservations(const vector<Reservation>& reservations) {
    if (reservations.empty()) {
        cout << "No reservations found.\n";
        return;
    }

    for (const Reservation& reservation : reservations) {
        cout << "\nName: " << reservation.name
             << "\nPhone: " << reservation.phone
             << "\nParty size: " << reservation.partySize
             << "\nSeats: ";

        for (const string& seat : reservation.seats) {
            cout << seat << ' ';
        }

        cout << '\n';
    }
}

int main() {
    Airplane airplane;

    while (true) {
        cout << "\nAirplane Reservation System\n"
             << "1. Add reservation\n"
             << "2. View all reservations\n"
             << "3. Search by contact name\n"
             << "4. Cancel reservation\n"
             << "5. View available seats\n"
             << "6. Save reservations\n"
             << "7. Load reservations\n"
             << "0. Exit\n";

        int choice = readInteger("Choice: ");

        if (choice == 0 || !cin) {
            break;
        }

        if (choice == 1) {
            string name = readText("Contact name: ");
            string phone = readText("Phone number: ");
            int partySize = readInteger("Party size: ");

            if (airplane.add(name, phone, partySize)) {
                cout << "Reservation added.\n";
                displayReservations(airplane.search(name));
            } else {
                cout << "Unable to reserve. Check the name, phone, "
                     << "party size, and available capacity.\n"
                     << "Contact names must be unique.\n";
            }
        } else if (choice == 2) {
            displayReservations(airplane.getReservations());
        } else if (choice == 3) {
            string name = readText("Contact name: ");
            displayReservations(airplane.search(name));
        } else if (choice == 4) {
            string name = readText("Contact name: ");

            cout << (airplane.cancel(name)
                     ? "Reservation canceled.\n"
                     : "Reservation not found.\n");
        } else if (choice == 5) {
            vector<string> seats = airplane.availableSeats();

            cout << seats.size() << " seats available:\n";

            for (const string& seat : seats) {
                cout << seat << ' ';
            }

            cout << '\n';
        } else if (choice == 6) {
            string filename = readText("Save filename: ");

            cout << (airplane.save(filename)
                     ? "Reservations saved.\n"
                     : "Could not save file.\n");
        } else if (choice == 7) {
            cout << "Loading replaces current reservations.\n";
            string filename = readText("Load filename: ");

            cout << (airplane.load(filename)
                     ? "Reservations loaded.\n"
                     : "Could not load valid data.\n");
        } else {
            cout << "Invalid choice.\n";
        }
    }

    cout << "Goodbye! Remember to save before exiting.\n";
    return 0;
}