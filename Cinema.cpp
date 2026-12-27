#include "Cinema.h"
#include <iostream>

using namespace std;

int Cinema::next_id = 1;

// конструкторы
Cinema::Cinema() : id(next_id++) {}

Cinema::Cinema(const string& name, const string& address, const string& category, 
    int quantity_seats, int quantity_halls, const string& status) : Cinema() {
        setName(name);
        setAddress(address);
        setCategory(category);
        setQuantitySeats(quantity_seats);
        setQuantityHalls(quantity_halls);
        setStatus(status);
    }
    
// геттеры
int Cinema::getId() const {return id; }
string Cinema::getName() const { return name; }
string Cinema::getAddress() const { return address; }
string Cinema::getCategory() const { return category; }
int Cinema::getQuantitySeats() const { return quantity_seats; }
int Cinema::getQuantityHalls() const { return quantity_halls; }
string Cinema::getStatus() const { return status; }

//сеттеры
void Cinema::setName(const string& value) { 
    if (!value.empty()) {
        name = value;
    }
}

void Cinema::setAddress(const string& value) {
    if (!value.empty()) {
        address = value;
    }
}

void Cinema::setCategory(const string& value) {
    if (!value.empty()) {
        category = value;
    }
}

void Cinema::setQuantitySeats(int value) {
    if (value > 0) {
        quantity_seats = value;
    }
}

void Cinema::setQuantityHalls(int value) {
    if (value > 0) {
        quantity_halls = value;
    }
}

void Cinema::setStatus(const string& value) {
    if (!value.empty()) {
        status = value;
    }
}

void Cinema::printInfo() const {
    cout << "ID: " << id << endl;
    cout << "Название: " << name << endl;
    cout << "Адрес: " << address << endl;
    cout << "Категория: " << category << endl;
    cout << "Количество мест: " << quantity_seats << endl;
    cout << "Количество залов: " << quantity_halls << endl;
    cout << "Статус: " << status << endl << endl;
}