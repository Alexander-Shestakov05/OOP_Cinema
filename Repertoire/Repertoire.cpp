#include "Repertoire.h"
#include <iostream>

using namespace std;

int Repertoire::next_id = 1;

Repertoire::Repertoire() : id(next_id++) {}

Repertoire::Repertoire(const string& date, int cinema_id, int film_id,
    const string& session, double price, int free_seats, int hall_number) : Repertoire () {
    setDate(date);
    setCinemaId(cinema_id);
    setFilmId(film_id);
    setSession(session);
    setPrice(price);
    setFreeSeats(free_seats);
    setHallNumber(hall_number);
}

int Repertoire::getId() const { return id; }
string Repertoire::getDate() const { return date; }
int Repertoire::getCinemaId() const { return cinema_id; }
int Repertoire::getFilmId() const { return film_id; }
string Repertoire::getSession() const { return session; }
double Repertoire::getPrice() const { return price; }
int Repertoire::getFreeSeats() const { return free_seats; }
int Repertoire::getHallNumber() const { return hall_number; }

void Repertoire::setDate(const string& value) {
    if (!value.empty()){
        date = value;
    }
}

void Repertoire::setCinemaId(int value) {
    if (value > 0){
        cinema_id = value;
    }
}

void Repertoire::setFilmId(int value) {
    if (value > 0){
        film_id = value;
    }
}

void Repertoire::setSession(const string& value) {
    if (!value.empty()){ 
        session = value;
    }
}

void Repertoire::setPrice(double value) {
    if (value > 0){
        price = value;
    }
}

void Repertoire::setFreeSeats(int value) {
    if (value >= 0){
        free_seats = value;
    }
}

void Repertoire::setHallNumber(int value) {
    if (value > 0){
        hall_number = value;
    }
}

void Repertoire::printInfo() const {
    cout << "ID: " << id << endl;
    cout << "Дата: " << date << endl;
    cout << "Кинотеатр: " << cinema_id << endl;
    cout << "Фильм: " << film_id << endl;
    cout << "Сеанс: " << session << endl;
    cout << "Цена: " << price << endl;
    cout << "Свободные места: " << free_seats << endl;
    cout << "Номер зала: " << hall_number << endl << endl;
}

