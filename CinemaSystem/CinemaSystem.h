#ifndef CINEMA_SYSTEM_H
#define CINEMA_SYSTEM_H

#include <vector>
#include "../Cinema/Cinema.h"
#include "../Film/Film.h"
#include "../Repertoire/Repertoire.h"

class CinemaSystem {
private:
    std::vector<Cinema> cinemas;
    std::vector<Film> films;
    std::vector<Repertoire> repertoires;
    bool cinemaExists(int id) const;
    bool filmExists(int id) const;
public:
    const std::vector<Cinema>& getCinemas() const;
    const std::vector<Film>& getFilms() const;
    const std::vector<Repertoire>& getRepertoires() const;
    const Cinema* findCinemaById(int id) const;
    

    void addCinema(const Cinema& cinema);
    void addFilm(const Film& film);
    bool addRepertoire(const Repertoire& repertoire);
    
};

#endif