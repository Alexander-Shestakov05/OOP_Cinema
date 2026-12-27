#include "Film.h"

int Film::next_id = 1;
Film::Film() : id(next_id++) {}

Film::Film(const std::string& name, const std::string& director, 
    const std::string& operator_name, const std::vector<std::string>& actors, 
    const std::string& genre, const std::string& film_studio) : Film() {
    setName(name);
    setDirector(director);
    setOperatorName(operator_name);
    setActors(actors);
    setGenre(genre);
    setFilmStudio(film_studio);
}

void Film::setName(const std::string& value) {
    if (!value.empty()) {
        name = value;
    }
}

void Film::setDirector(const std::string& value) {
    if (!value.empty()) {
        director = value;
    }
}

void Film::setOperatorName(const std::string& value) {
    if (!value.empty()) {
        operator_name = value;
    }
}

void Film::setActors(const std::vector<std::string>& value) {
    if (!value.empty()) {
        actors = value;
    }
}

void Film::setGenre(const std::string& value) {
    if (!value.empty()) {
        genre = value;
    }
}

void Film::setFilmStudio(const std::string& value) {
    if (!value.empty()) {
        film_studio = value;
    }
}


