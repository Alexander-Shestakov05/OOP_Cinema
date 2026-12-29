#include "CinemaSystem.h"
#include <algorithm>
#include <cmath>
#include <time.h>

using namespace std;

// true если корректная, false если нет
static bool nonblank(const string& value) {
    return value.find_first_not_of(" \t\r\n") != string::npos
        && value.find_first_of("\r\n") == string::npos;
}

// Сравнение без учета регистра для ASCII и русских букв в UTF-8.
static string lower(string value) {
    const string upperRussian = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const string lowerRussian = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    for (size_t i = 0; i < value.size(); i++) {
        if (value[i] >= 'A' && value[i] <= 'Z') {
            value[i] = value[i] - 'A' + 'a';
        } else if (i + 1 < value.size()) {
            // Русские буквы в UTF-8 занимают два байта.
            size_t position = upperRussian.find(value.substr(i, 2));
            if (position != string::npos && position % 2 == 0) {
                value[i] = lowerRussian[position];
                value[i + 1] = lowerRussian[position + 1];
                i++;
            }
        }
    }
    return value;
}

static bool validCinema(const Cinema& c) {
    return nonblank(c.getName()) && nonblank(c.getAddress()) && nonblank(c.getCategory())
        && nonblank(c.getStatus()) && c.getQuantitySeats() > 0 && c.getQuantityHalls() > 0;
}
static bool validFilm(const Film& f) {
    if (!nonblank(f.getName()) || !nonblank(f.getDirector()) || !nonblank(f.getOperatorName())
        || !nonblank(f.getGenre()) || !nonblank(f.getFilmStudio())) {
            return false;
        }
    for (const string& actor : f.getActors()) {
        if (!nonblank(actor)) {
            return false;
        }
    }
    return f.getActors().size() <= 10000;
}
const vector<Cinema>& CinemaSystem::getCinemas() const { return cinemas; }
const vector<Film>& CinemaSystem::getFilms() const { return films; }
const vector<Repertoire>& CinemaSystem::getRepertoires() const { return repertoires; }

const Cinema* CinemaSystem::findCinemaById(int id) const {
    for (const Cinema& cinema : cinemas)
        if (cinema.getId() == id) return &cinema;
    return nullptr;
}
const Film* CinemaSystem::findFilmById(int id) const {
    for (const Film& film : films)
        if (film.getId() == id) return &film;
    return nullptr;
}
const Repertoire* CinemaSystem::findRepertoireById(int id) const {
    for (const Repertoire& repertoire : repertoires)
        if (repertoire.getId() == id) return &repertoire;
    return nullptr;
}

bool CinemaSystem::validDate(const string& date) {
    if (date.size() != 10 || date[2] != '.' || date[5] != '.') return false;
    for (size_t i = 0; i < date.size(); i++)
        if (((i != 2) && (i != 5)) && (date[i] < '0' || date[i] > '9')) return false;
    int day = stoi(date.substr(0, 2)), month = stoi(date.substr(3, 2)), year = stoi(date.substr(6, 4));
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) days[1] = 29;
    return day <= days[month - 1];
}
bool CinemaSystem::validTime(const string& time) {
    if (time.size() != 5 || time[2] != ':') return false;
    for (size_t i = 0; i < time.size(); i++)
        if ((i != 2) && (time[i] < '0' || time[i] > '9')) return false;
    return stoi(time.substr(0,2)) < 24 && stoi(time.substr(3,2)) < 60;
}

bool CinemaSystem::validRepertoire(const Repertoire& r, int ignoredId) const {
    const Cinema* cinema = findCinemaById(r.getCinemaId());
    if (!cinema || !findFilmById(r.getFilmId()) || !validDate(r.getDate()) || !validTime(r.getSession())
        || !isfinite(r.getPrice()) || r.getPrice() <= 0 || r.getFreeSeats() < 0
        || r.getFreeSeats() > (*cinema).getQuantitySeats()
        || r.getHallNumber() < 1 || r.getHallNumber() > (*cinema).getQuantityHalls()) return false;
    // В одном зале не может быть двух сеансов с одним временем начала.
    for (const Repertoire& existing : repertoires)
        if (existing.getId() != ignoredId && existing.getCinemaId() == r.getCinemaId()
            && existing.getDate() == r.getDate() && existing.getSession() == r.getSession()
            && existing.getHallNumber() == r.getHallNumber()) return false;
    return true;
}
bool CinemaSystem::addCinema(const Cinema& cinema) {
    if (!validCinema(cinema) || findCinemaById(cinema.getId())) {
        return false;
    }
    cinemas.push_back(cinema);
    return true;
}
bool CinemaSystem::addFilm(const Film& film) {
    if (!validFilm(film) || findFilmById(film.getId())) return false;
    films.push_back(film);
    return true;
}
bool CinemaSystem::addRepertoire(const Repertoire& repertoire) {
    if (findRepertoireById(repertoire.getId()) || !validRepertoire(repertoire, 0)) return false;
    repertoires.push_back(repertoire);
    return true;
}
bool CinemaSystem::updateCinema(const Cinema& cinema) {
    if (!validCinema(cinema)) return false;
    for (const Repertoire& r : repertoires)
        if (r.getCinemaId() == cinema.getId() && (r.getHallNumber() > cinema.getQuantityHalls()
            || r.getFreeSeats() > cinema.getQuantitySeats())) return false;
    for (Cinema& c : cinemas) if (c.getId() == cinema.getId()) { c = cinema; return true; }
    return false;
}
bool CinemaSystem::updateFilm(const Film& film) {
    if (!validFilm(film)) return false;
    for (Film& f : films) if (f.getId() == film.getId()) { f = film; return true; }
    return false;
}
bool CinemaSystem::updateRepertoire(const Repertoire& repertoire) {
    if (!validRepertoire(repertoire, repertoire.getId())) return false;
    for (Repertoire& r : repertoires) if (r.getId() == repertoire.getId()) { r = repertoire; return true; }
    return false;
}
bool CinemaSystem::removeCinema(int id) {
    for (const Repertoire& r : repertoires) if (r.getCinemaId() == id) return false;
    for (size_t i = 0; i < cinemas.size(); i++) {
        if (cinemas[i].getId() == id) {
            cinemas.erase(cinemas.begin() + i);
            return true;
        }
    }
    return false;
}
bool CinemaSystem::removeFilm(int id) {
    for (const Repertoire& r : repertoires) if (r.getFilmId() == id) return false;
    for (size_t i = 0; i < films.size(); i++) {
        if (films[i].getId() == id) {
            films.erase(films.begin() + i);
            return true;
        }
    }
    return false;
}
bool CinemaSystem::removeRepertoire(int id) {
    for (size_t i = 0; i < repertoires.size(); i++) {
        if (repertoires[i].getId() == id) {
            repertoires.erase(repertoires.begin() + i);
            return true;
        }
    }
    return false;
}

vector<const Repertoire*> CinemaSystem::findCinemaSchedule(int cinemaId, const string& date) const {
    vector<const Repertoire*> result;
    for (const Repertoire& r : repertoires)
        if (r.getCinemaId() == cinemaId && (date.empty() || r.getDate() == date)) result.push_back(&r);
    return result;
}
vector<const Cinema*> CinemaSystem::findCinemasByGenre(const string& genre, const string& date) const {
    vector<const Cinema*> result;
    const string key = lower(genre);
    for (const Repertoire& r : repertoires) {
        if (!date.empty() && r.getDate() != date) continue;
        const Film* f = findFilmById(r.getFilmId());
        const Cinema* c = findCinemaById(r.getCinemaId());
        if (f && c && lower(f->getGenre()) == key
            && find(result.begin(), result.end(), c) == result.end()) result.push_back(c);
    }
    return result;
}
vector<const Repertoire*> CinemaSystem::findSessions(int cinemaId, const string& date, const string& session) const {
    vector<const Repertoire*> result;
    for (const Repertoire& r : repertoires)
        if (r.getCinemaId() == cinemaId && r.getDate() == date && r.getSession() == session) result.push_back(&r);
    return result;
}
vector<const Repertoire*> CinemaSystem::findFilmsByDirector(const string& director, const string& date) const {
    vector<const Repertoire*> result;
    const string key = lower(director);
    for (const Repertoire& r : repertoires) {
        const Film* f = findFilmById(r.getFilmId());
        if (f && lower(f->getDirector()) == key && (date.empty() || r.getDate() == date))
            result.push_back(&r);
    }
    return result;
}
