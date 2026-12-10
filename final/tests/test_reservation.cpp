#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "../src/reservation.hpp"

#include <fstream>

using namespace std;

TEST_CASE("New airplane has twenty available seats") {
    Airplane airplane;

    CHECK(airplane.availableSeats().size() == 20);
    CHECK(airplane.getReservations().empty());
}

TEST_CASE("Add a reservation and assign seats") {
    Airplane airplane;

    CHECK(airplane.add("Jane Doe", "555-1234", 2));

    vector<Reservation> matches = airplane.search("Jane Doe");

    CHECK(matches.size() == 1);

    if (matches.size() == 1) {
        CHECK(matches[0].name == "Jane Doe");
        CHECK(matches[0].phone == "555-1234");
        CHECK(matches[0].partySize == 2);

        vector<string> expected{"1A", "1B"};
        CHECK(matches[0].seats == expected);
    }

    CHECK(airplane.availableSeats().size() == 18);
}

TEST_CASE("Reject invalid reservations") {
    Airplane airplane;

    CHECK(!airplane.add("", "555-1234", 2));
    CHECK(!airplane.add("   ", "555-1234", 2));
    CHECK(!airplane.add("Jane", "", 2));
    CHECK(!airplane.add("Jane", "   ", 2));
    CHECK(!airplane.add("Jane", "555-1234", 0));
    CHECK(!airplane.add("Jane", "555-1234", -1));
    CHECK(!airplane.add("Jane", "555-1234", 21));

    CHECK(airplane.getReservations().empty());
    CHECK(airplane.availableSeats().size() == 20);
}

TEST_CASE("Reject duplicate contact names") {
    Airplane airplane;

    CHECK(airplane.add("Jane", "555-1234", 2));
    CHECK(!airplane.add("Jane", "555-5678", 1));

    CHECK(airplane.getReservations().size() == 1);
    CHECK(airplane.availableSeats().size() == 18);
}

TEST_CASE("A full airplane rejects another reservation") {
    Airplane airplane;

    CHECK(airplane.add("Group", "555-1234", 20));
    CHECK(airplane.availableSeats().empty());

    CHECK(!airplane.add("Extra", "555-5678", 1));
    CHECK(airplane.getReservations().size() == 1);
}

TEST_CASE("Reject a party larger than remaining capacity") {
    Airplane airplane;

    CHECK(airplane.add("Group", "555-1234", 18));
    CHECK(!airplane.add("Extra", "555-5678", 3));

    CHECK(airplane.availableSeats().size() == 2);
    CHECK(airplane.getReservations().size() == 1);
}

TEST_CASE("Search uses the exact contact name") {
    Airplane airplane;

    CHECK(airplane.add("Jane Doe", "555-1234", 1));

    CHECK(airplane.search("Jane Doe").size() == 1);
    CHECK(airplane.search("Jane").empty());
    CHECK(airplane.search("jane doe").empty());
    CHECK(airplane.search("Missing").empty());
}

TEST_CASE("Cancellation releases seats") {
    Airplane airplane;

    CHECK(airplane.add("Jane", "555-1234", 3));
    CHECK(airplane.cancel("Jane"));

    CHECK(airplane.availableSeats().size() == 20);
    CHECK(airplane.search("Jane").empty());
    CHECK(!airplane.cancel("Missing"));
}

TEST_CASE("Canceled seats can be assigned again") {
    Airplane airplane;

    CHECK(airplane.add("Jane", "555-1234", 2));
    CHECK(airplane.add("John", "555-5678", 1));
    CHECK(airplane.cancel("Jane"));
    CHECK(airplane.add("Sam", "555-9999", 2));

    vector<Reservation> matches = airplane.search("Sam");

    CHECK(matches.size() == 1);

    if (matches.size() == 1) {
        vector<string> expected{"1A", "1B"};
        CHECK(matches[0].seats == expected);
    }

    CHECK(airplane.availableSeats().size() == 17);
}

TEST_CASE("Save and load preserve reservation details") {
    Airplane original;

    CHECK(original.add("Jane Doe", "555-1234", 2));
    CHECK(original.add("John Smith", "555-5678", 1));
    CHECK(original.cancel("Jane Doe"));
    CHECK(original.save("build/test_reservations.txt"));

    Airplane loaded;

    CHECK(loaded.load("build/test_reservations.txt"));

    vector<Reservation> matches = loaded.search("John Smith");

    CHECK(matches.size() == 1);

    if (matches.size() == 1) {
        CHECK(matches[0].phone == "555-5678");
        CHECK(matches[0].partySize == 1);

        vector<string> expected{"1C"};
        CHECK(matches[0].seats == expected);
    }

    CHECK(loaded.search("Jane Doe").empty());
    CHECK(loaded.availableSeats().size() == 19);
}

TEST_CASE("Invalid files preserve existing reservations") {
    ofstream output("build/invalid.txt");

    CHECK(output.is_open());

    if (output.is_open()) {
        // A reservation cannot assign the same seat twice.
        output << "1\n\"Jane\" \"555-1234\" 2 1A 1A\n";
        output.close();

        CHECK(!output.fail());

        Airplane airplane;

        CHECK(airplane.add("Existing", "555-9999", 1));
        CHECK(!airplane.load("build/invalid.txt"));

        CHECK(airplane.search("Existing").size() == 1);
        CHECK(airplane.availableSeats().size() == 19);
    }
}

TEST_CASE("Empty airplane can be saved and loaded") {
    Airplane original;

    CHECK(original.save("build/empty.txt"));

    Airplane loaded;

    CHECK(loaded.add("Temporary", "555-1234", 1));
    CHECK(loaded.load("build/empty.txt"));

    CHECK(loaded.getReservations().empty());
    CHECK(loaded.availableSeats().size() == 20);
}