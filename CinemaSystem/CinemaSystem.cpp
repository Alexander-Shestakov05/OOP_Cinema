#include "CinemaSystem.h"

using namespace std;

const vector<Cinema>& CinemaSystem::getCinemas() const {
    return cinemas;
}

const vector<Film>& CinemaSystem::getFilms() const {
    return films;
}

const vector<Repertoire>& CinemaSystem::getRepertoires() const {
    return repertoires;
}

const Cinema* CinemaSystem::findCinemaById(int id) const {
    for (const Cinema& cinema : cinemas) {
        if (cinema.getId() == id) {
            return &cinema;
        }
    }
    return nullptr;
}

void CinemaSystem::addCinema(const Cinema& cinema) {
    cinemas.push_back(cinema);
}

void CinemaSystem::addFilm(const Film& film) {
    films.push_back(film);
}

bool CinemaSystem::cinemaExists(int id) const {
    for (const Cinema& cinema : cinemas) {
        if (cinema.getId() == id) {
            return true;
        }
    }
    return false;
}

bool CinemaSystem::filmExists(int id) const {
    for (const Film& film : films) {
        if (film.getId() == id) {
            return true;
        }
    }
    return false;
}

bool CinemaSystem::addRepertoire(const Repertoire& repertoire) {
    if (!cinemaExists(repertoire.getCinemaId())) {
        return false;
    }
    if (!filmExists(repertoire.getFilmId())) {
        return false;
    }

    repertoires.push_back(repertoire);

    return true;
}

