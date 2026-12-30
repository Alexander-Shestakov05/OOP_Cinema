#ifndef CINEMA_SYSTEM_H
#define CINEMA_SYSTEM_H

#include <vector>
#include <string>
#include <pqxx/pqxx>
#include "../Cinema/Cinema.h"
#include "../Film/Film.h"
#include "../Repertoire/Repertoire.h"

// Результат запроса о сеансе: запись репертуара и названия из связанных таблиц.
struct SessionInfo {
    Repertoire repertoire;
    std::string cinemaName;
    std::string filmName;
};

class CinemaSystem {
private:
    pqxx::connection db;

    // Выполняем запрос и завершаем транзакцию.
    pqxx::result execute(const std::string& sql, const pqxx::params& params = {});

    // Преобразуем строки результата PostgreSQL в наши объекты.
    static Cinema readCinema(const pqxx::row& row);
    static Film readFilm(const pqxx::row& row);
    static Repertoire readRepertoire(const pqxx::row& row);
    static std::vector<SessionInfo> readSessions(const pqxx::result& result);

public:
    CinemaSystem(const std::string& connectionString);

    std::vector<Cinema> getCinemas();
    std::vector<Film> getFilms();
    std::vector<SessionInfo> getRepertoires();

    // Если запись найдена, записываем её в переданный по ссылке объект.
    bool findCinemaById(int id, Cinema& cinema);
    bool findFilmById(int id, Film& film);
    bool findRepertoireById(int id, Repertoire& repertoire);

    void addCinema(const Cinema& cinema);
    void addFilm(const Film& film);
    void addRepertoire(const Repertoire& repertoire);
    void updateCinema(const Cinema& cinema);
    void updateFilm(const Film& film);
    void updateRepertoire(const Repertoire& repertoire);
    void removeCinema(int id);
    void removeFilm(int id);
    void removeRepertoire(int id);

    std::vector<SessionInfo> findCinemaSchedule(int cinemaId, const std::string& date);
    std::vector<Cinema> findCinemasByGenre(const std::string& genre, const std::string& date);
    std::vector<SessionInfo> findSessions(int cinemaId, const std::string& date, const std::string& session);
    std::vector<SessionInfo> findFilmsByDirector(const std::string& director, const std::string& date);

    static bool validDate(const std::string& date);
    static bool validTime(const std::string& time);
};

#endif
