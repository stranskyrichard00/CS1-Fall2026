CXX = g++
CXXFLAGS = -c -g -Wall -std=c++17

PROGRAM = menu.exe

# list .cpp files separated by space
SRC = $(wildcard src/*.cpp)
TEST_FILES = $(wildcard tests/*.cpp)

all: build doctest run clean

build:
	$(CXX) $(CXXFLAGS) $(SRC)
	$(CXX) -o $(PROGRAM) *.o

run: build
	./$(PROGRAM)
	
# make clean rule
# delete object and binary files
clean:
	find . -name "*.o" -delete
	find . -name "*.dSYM" -type d -exec rm -rf {} + 2>/dev/null || true
	find . -name "*.exe" -delete
	find . -name "*.out" -delete
	find . -name "*.pch" -delete
	find . -name "build" -delete

assert: build
	./$(PROGRAM) test

doctest:
	mkdir -p build
	$(CXX) -g -Wall -std=c++17 -Isrc -Iincludes -I.build tests/test_reservation.cpp src/reservation.cpp -o test_Airplane_Reservation
	./test_Airplane_Reservation