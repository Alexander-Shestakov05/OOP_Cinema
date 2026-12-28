#include "Film.h"
#include <iostream>

using namespace std;
int Film::next_id = 1;

Film::Film() : id(next_id++) {}

Film::Film(const string& name, const string& director, 
    const string& operator_name, const vector<string>& actors, 
    const string& genre, const string& film_studio) : Film() {
    setName(name);
    setDirector(director);
    setOperatorName(operator_name);
    setActors(actors);
    setGenre(genre);
    setFilmStudio(film_studio);
}

int Film::getId() const { return id; }
string Film::getName() const { return name; }
string Film::getDirector() const { return director; }
string Film::getOperatorName() const { return operator_name; }
const vector<string>& Film::getActors() const { return actors; }
string Film::getGenre() const { return genre; }
string Film::getFilmStudio() const { return film_studio; }

void Film::setName(const string& value) {
    if (!value.empty()) {
        name = value;
    }
}

void Film::setDirector(const string& value) {
    if (!value.empty()) {
        director = value;
    }
}

void Film::setOperatorName(const string& value) {
    if (!value.empty()) {
        operator_name = value;
    }
}

void Film::setActors(const vector<string>& value) {
    actors = value;
}

void Film::setGenre(const string& value) {
    if (!value.empty()) {
        genre = value;
    }
}

void Film::setFilmStudio(const string& value) {
    if (!value.empty()) {
        film_studio = value;
    }
}

void Film::printInfo() const {
    cout << "ID: " << id << endl;
    cout << "Название: " << name << endl;
    cout << "Режиссер: " << director << endl;
    cout << "Оператор: " << operator_name << endl;
    cout << "Актеры: ";
    for (size_t i = 0; i < actors.size(); ++i) {
        if (i != 0) cout << ", ";
        cout << actors[i];
    }
    cout << endl;
    cout << "Жанр: " << genre << endl;
    cout << "Киностудия: " << film_studio << endl << endl;
}


