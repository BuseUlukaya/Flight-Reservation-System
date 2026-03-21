#include <iostream>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <cctype>
#include "202311079_lab_project.h"
using namespace std;

//=================================================================================================================================
// PASSENGER
//=================================================================================================================================

Passenger::Passenger() {}

Passenger::Passenger(string name, string surname, char gender) {
    this->name = name;
    this->surname = surname;
    this->gender = gender;
}

void Passenger::setName(string name) {
    this->name = name;
}

void Passenger::setSurname(string surname) {
    this->surname = surname;
}

void Passenger::setGender(char gender) {
    this->gender = gender;
}

string Passenger::getName() const {
    return name;
}

string Passenger::getSurname() const {
    return surname;
}

char Passenger::getGender() const {
    return gender;
}

bool Passenger::operator==(const Passenger& other) const {
    return name == other.name && surname == other.surname && gender == other.gender;
}

ostream& operator<<(ostream& out, const Passenger& passenger) {
    out << "Name: " << passenger.getName() << endl;
    out << "Surname: " << passenger.getSurname() << endl;
    out << "Gender:" << passenger.getGender() << endl;
    return out;
}

//==============================================================================================================================
// FLIGHT
//==============================================================================================================================

Flight::Flight() {
    maxSeats = 40;
}

Flight::Flight(string flightNo, string destination, int maxSeats) {
    this->flightNo = flightNo;
    this->destination = destination;
    if (maxSeats > 80) {
        throw runtime_error("The biggest number is 80!");
    }
    this->maxSeats = maxSeats;
}

void Flight::setFlightNo(string flightNo) {
    this->flightNo = flightNo;
}

void Flight::setDestination(string destination) {
    this->destination = destination;
}

void Flight::setMaxSeats(int maxSeats) {
    if (maxSeats > 80) {
        throw runtime_error("The biggest number is 80!");
    }
    this->maxSeats = maxSeats;
}

string Flight::getFlightNo() const {
    return flightNo;
}

string Flight::getDestination() const {
    return destination;
}

int Flight::getMaxSeats() const {
    return maxSeats;
}

int Flight::getAvailableSeats() const {
    return maxSeats - passengers.size();
}

int Flight::numberOfPassengers() const {
    return passengers.size();
}

bool Flight::isFlyingTo(const string& destination) const {
        if(this->destination == destination) {
            return true;
        }
    return false;
}

//================================================================================================================================
// SEAT HELPERS
//================================================================================================================================

bool Flight::isSeatTaken(const string& seatNo) const {
    for(int j=0; j<seatNumbers.size(); j++) {
        if(seatNumbers[j] == seatNo) {
            return true;
        }
    }
    return false;
}

void Flight::displaySeatingPlan() const {
    int seatCount = 0;
    int row = 1;

    while (seatCount < maxSeats) {
        
        for (char c = 'A'; c <= 'D'; c++) {

            if (seatCount >= maxSeats)
                break;

            string seat = to_string(row) + c;

            if (isSeatTaken(seat))
                cout << seat << " X  ";
            else
                cout << seat << " O  ";

            seatCount++;
        }

        cout << endl;
        row++;
    }
}

//==================================================================================================================================
// MAIN OPERATIONS
//==================================================================================================================================

void Flight::reserveSeat(const Passenger& passenger, string seatNo) {
    if(passengers.size() >= maxSeats) {
        throw runtime_error("Full!");
    }
    if (isSeatTaken(seatNo)) {
        throw runtime_error("Seat is already taken!");
    }
    for (int i = 0; i < passengers.size(); i++) {
        if (passengers[i] == passenger) {
            throw runtime_error("Passenger already exists!");
        }
    }
    passengers.push_back(passenger);
    seatNumbers.push_back(seatNo);
}

void Flight::cancelReservation(const Passenger& passenger) {
    for (int k = 0; k < passengers.size(); k++) {
        if (passengers[k].getName() == passenger.getName() && passengers[k].getSurname() == passenger.getSurname()) {
            passengers.erase(passengers.begin() + k);
            seatNumbers.erase(seatNumbers.begin() + k);
            return;
        }
    }

    throw runtime_error("Passenger is not!");
}

void Flight::printPassengers() const {
    cout << "Passenger List for Flight " << flightNo << ":" << endl;
    cout << left << setw(5) << "Seat" << "|"
         << setw(15) << "Passenger Name" << "|"
         << "Gender" << endl;

    cout << "----|---------------|------" << endl;

    for (int i = 0; i < passengers.size(); i++) {
        string fullName = passengers[i].getName() + " " + passengers[i].getSurname();

        if (fullName.length() > 15) {
            fullName = fullName.substr(0, 14) + ".";
        }

        cout << left << setw(5) << seatNumbers[i] << "|"
             << setw(15) << fullName << "|"
             << passengers[i].getGender() << endl;
    }
}

//================================================================================================================================
// FLIGHT MANAGER
//================================================================================================================================

void FlightManager::addFlight(const Flight& flight) {
    flights.push_back(flight);
}

bool FlightManager::removeFlight(const string& flightNumber) {
    for (int j = 0; j < flights.size(); j++) {
        if (flights[j].getFlightNo() == flightNumber) {
            flights.erase(flights.begin() + j);
            return true;
        }
    }
    return false;
}

void FlightManager::listAllFlights() const {
    for(int i=0; i<flights.size(); i++) {
        cout << "Flight no: " << flights[i].getFlightNo() << endl;
        cout << "Destination: " << flights[i].getDestination() << endl;
        cout << "Max seats: " << flights[i].getMaxSeats() << endl;
        cout << "Available seats: " << flights[i].getAvailableSeats() << endl;
    }
}

Flight* FlightManager::getFlightByNumber(const string& flightNumber) {
    for(int i=0; i< flights.size(); i++) {
        if(flights[i].getFlightNo() == flightNumber) {
            return &flights[i];
        }
    }
    return nullptr;
}

Flight* FlightManager::getFlightByDestination(const string& destination) {
    for(int i=0; i< flights.size(); i++) {
        if(flights[i].getDestination() == destination) {
            return &flights[i];
        }
    }
    return nullptr;
}


int main() {
    FlightManager manager;
    int choice;

    do {
        try {
            cout << "========== Flight Management ==========\n";
            cout << "1. Add a Flight\n";
            cout << "2. Remove a Flight\n";
            cout << "3. List All Flights\n";
            cout << "4. Select a Flight and Manage Passengers\n";
            cout << "0. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string flightNo, destination;
                int maxSeats;

                cout << "Enter flight number: ";
                cin >> flightNo;

                cout << "Enter destination: ";
                cin.ignore();
                getline(cin, destination);

                cout << "Enter maximum number of seats (even and <= 80): ";
                cin >> maxSeats;

                if (maxSeats <= 0 || maxSeats > 80 || maxSeats % 2 != 0) {
                    throw runtime_error("Seat number must be even and at most 80!");
                }

                Flight newFlight(flightNo, destination, maxSeats);
                manager.addFlight(newFlight);
                cout << "Flight added successfully.\n";
            }

           else if (choice == 2) {
                string flightNo;

                cout << "Enter flight number to remove: ";
                cin >> flightNo;

                if (manager.removeFlight(flightNo)) {
                    cout << "Flight removed successfully.\n";
                } else {
                    cout << "Flight not found!\n";
                }
            }

            else if (choice == 3) {
                manager.listAllFlights();
            }

            else if (choice == 4) {
                string flightNo;

                cout << "Enter flight number: ";
                cin >> flightNo;

                Flight* selectedFlight = manager.getFlightByNumber(flightNo);

                if (selectedFlight == nullptr) {
                    throw runtime_error("Flight not found!");
                }

                int chc = -1;

                do {
                    try {
                        cout << "\n====== Passenger Management ======\n";
                        cout << "1. Reserve a Seat\n";
                        cout << "2. Cancel a Reservation\n";
                        cout << "3. View Passenger List\n";
                        cout << "4. Back\n";
                        cout << "Enter your choice: ";
                        cin >> chc;

                        if (chc == 1) {
                            string name, surname, seatNo;
                            char gender;

                            selectedFlight->displaySeatingPlan();

                            cout << "Enter seat number: ";
                            cin >> seatNo;

                            cout << "Enter name: ";
                            cin >> name;

                            cout << "Enter surname: ";
                            cin >> surname;

                            cout << "Enter gender (M/F): ";
                            cin >> gender;
                            gender = toupper(gender);

                            if (gender != 'M' && gender != 'F') {
                                throw runtime_error("Invalid gender!");
                            }

                            Passenger p(name, surname, gender);
                            selectedFlight->reserveSeat(p, seatNo);

                            cout << "Seat reserved successfully.\n";
                        }

                        else if (chc == 2) {
                            string name, surname;
                            char gender;

                            cout << "Enter name: ";
                            cin >> name;

                            cout << "Enter surname: ";
                            cin >> surname;

                            cout << "Enter gender (M/F): ";
                            cin >> gender;
                            gender = toupper(gender);

                            if (gender != 'M' && gender != 'F') {
                                throw runtime_error("Invalid gender!");
                            }

                            Passenger p(name, surname, gender);
                            selectedFlight->cancelReservation(p);

                            cout << "Reservation cancelled successfully.\n";
                        }

                        else if (chc == 3) {
                            selectedFlight->printPassengers();
                        }

                        else if (chc == 4) {
                            cout << "Returning...\n";
                        }

                        else {
                            throw runtime_error("Invalid menu choice!");
                        }

                    } catch (exception& e) {
                        cout << "Error: " << e.what() << endl;
                    }

                } while (chc != 4);
            }

            else if (choice == 0) {
                cout << "Exiting program...\n";
            }

            else {
                throw runtime_error("Invalid menu choice!");
            }

        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}