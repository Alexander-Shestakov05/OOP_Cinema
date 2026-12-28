#ifndef CINEMA_SYSTEM_H
#define CINEMA_SYSTEM_H

#include <vector>
#include <string>
#include "../Cinema/Cinema.h"
#include "../Film/Film.h"
#include "../Repertoire/Repertoire.h"

class CinemaSystem {
private:
    std::vector<Cinema> cinemas;
    std::vector<Film> films;
    std::vector<Repertoire> repertoires;
    bool validRepertoire(const Repertoire& repertoire, int ignoredId) const;
    int loadCinemas(const std::string& path);
    int loadFilms(const std::string& path);
    int loadRepertoires(const std::string& path);
public:
    const std::vector<Cinema>& getCinemas() const;
    const std::vector<Film>& getFilms() const;
    const std::vector<Repertoire>& getRepertoires() const;
    const Cinema* findCinemaById(int id) const;
    const Film* findFilmById(int id) const;
    const Repertoire* findRepertoireById(int id) const;

    bool addCinema(const Cinema& cinema);
    bool addFilm(const Film& film);
    bool addRepertoire(const Repertoire& repertoire);
    bool updateCinema(const Cinema& cinema);
    bool updateFilm(const Film& film);
    bool updateRepertoire(const Repertoire& repertoire);
    bool removeCinema(int id);
    bool removeFilm(int id);
    bool removeRepertoire(int id);

    // Запросы: указатели действительны до изменения соответствующего вектора.
    std::vector<const Repertoire*> findCinemaSchedule(int cinemaId, const std::string& date) const;
    std::vector<const Cinema*> findCinemasByGenre(const std::string& genre, const std::string& date) const;
    std::vector<const Repertoire*> findSessions(int cinemaId, const std::string& date, const std::string& session) const;
    std::vector<const Repertoire*> findFilmsByDirector(const std::string& director, const std::string& date) const;

    static bool validDate(const std::string& date);
    static bool validTime(const std::string& time);
    bool loadData(const std::string& directory, std::string& error);
    void saveCinemas(const std::string& directory) const;
    void saveFilms(const std::string& directory) const;
    void saveRepertoires(const std::string& directory) const;
};

#endif
