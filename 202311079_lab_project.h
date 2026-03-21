#ifndef FLIGHTSYSTEM_H
#define FLIGHTSYSTEM_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Passenger {
private:
    string name;
    string surname;
    char gender;

public:
    Passenger();
    Passenger(string name, string surname, char gender);

    void setName(string name);
    void setSurname(string surname);
    void setGender(char gender);

    string getName() const;
    string getSurname() const;
    char getGender() const;

    bool operator==(const Passenger& other) const;
    friend ostream& operator<<(ostream& out, const Passenger& passenger);
};

class Flight {
private:
    string flightNo;
    string destination;
    int maxSeats;
    int numPassengers;
    vector<Passenger> passengers;
    vector<string> seatNumbers;

public:
    Flight();
    Flight(string flightNo, string destination, int maxSeats = 40);

    void setFlightNo(string flightNo);
    void setDestination(string destination);
    void setMaxSeats(int maxSeats);

    string getFlightNo() const;
    string getDestination() const;
    int getMaxSeats() const;
    int getAvailableSeats() const;
    int numberOfPassengers() const;

    void reserveSeat(const Passenger& passenger, string seatNo);
    void cancelReservation(const Passenger& passenger);
    void printPassengers() const;
    bool isFlyingTo(const string& destination) const;

    bool isSeatTaken(const string& seatNo) const;
    void displaySeatingPlan() const;
};

class FlightManager {
private:
    vector<Flight> flights;

public:
    void addFlight(const Flight& flight);
    bool removeFlight(const string& flightNumber);
    void listAllFlights() const;

    Flight* getFlightByNumber(const string& flightNumber);
    Flight* getFlightByDestination(const string& destination);
};

#endif