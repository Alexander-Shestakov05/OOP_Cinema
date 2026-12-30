#include "CinemaSystem.h"
#include <stdexcept>

using namespace std;

CinemaSystem::CinemaSystem(const string& connectionString) : db(connectionString) {
    // Единый формат даты в ответах PostgreSQL: ГГГГ-ММ-ДД.
    db.set_verbosity(pqxx::error_verbosity::terse);

    execute("SET DateStyle TO ISO, YMD");
}

// pqxx::work начинает транзакцию; commit сохраняет изменения.
// Если PostgreSQL выдаст ошибку, транзакция будет отменена.
pqxx::result CinemaSystem::execute(const string& sql, const pqxx::params& params) {
    pqxx::work transaction(db);
    pqxx::result result = transaction.exec(sql, params);
    transaction.commit();
    return result;
}

// Преобразование даты из пользовательского формата в формат PostgreSQL.
static string sqlDate(const string& date) {
    if (date.empty()) return "";
    if (!CinemaSystem::validDate(date)) {
        throw invalid_argument("Некорректная дата.");
    }
    return date.substr(6, 4) + "-" + date.substr(3, 2) + "-" + date.substr(0, 2);
}

Cinema CinemaSystem::readCinema(const pqxx::row& row) {
    Cinema c(row["name"].as<string>(),
             row["address"].as<string>(),
             row["category"].as<string>(),
             row["quantity_seats"].as<int>(),
             row["quantity_halls"].as<int>(),
             row["status"].as<string>());
    c.id = row["id"].as<int>();
    return c;
}

Film CinemaSystem::readFilm(const pqxx::row& row) {
    pqxx::array<string> sqlActors = row["actors"].as_sql_array<string>();

    vector<string> actors(sqlActors.cbegin(), sqlActors.cend());

    Film f(row["name"].as<string>(),
           row["director"].as<string>(),
           row["operator_name"].as<string>(),
           actors,
           row["genre"].as<string>(),
           row["film_studio"].as<string>());

    f.id = row["id"].as<int>();

    return f;
}

Repertoire CinemaSystem::readRepertoire(const pqxx::row& row) {

    Repertoire r(row["date"].as<string>(),
                 row["cinema_id"].as<int>(),
                 row["film_id"].as<int>(),
                 row["session"].as<string>().substr(0, 5),
                 row["price"].as<double>(),
                 row["free_seats"].as<int>(),
                 row["hall_number"].as<int>());
    r.id = row["id"].as<int>();
    return r;
}

vector<SessionInfo> CinemaSystem::readSessions(const pqxx::result& result) { // передаю ссылку, т.к. при этом не изменяется счетчик

    vector<SessionInfo> sessions;
    for (const pqxx::row& row : result) { 
        SessionInfo info;
        info.repertoire = readRepertoire(row);
        info.cinemaName = row["cinema_name"].as<string>();
        info.filmName = row["film_name"].as<string>();
        sessions.push_back(info);
    }
    return sessions;
}

// Получение записей. Векторы содержат только результаты текущего запроса.
vector<Cinema> CinemaSystem::getCinemas() {
    pqxx::result result = execute("SELECT * FROM cinemas ORDER BY id");
    vector<Cinema> cinemas;
    for (const pqxx::row& row : result) cinemas.push_back(readCinema(row));
    // for (size_t i = 0; i < result.size(); i++) cinemas.push_back(readCinema(result[i]));
    return cinemas;
}

vector<Film> CinemaSystem::getFilms() {
    pqxx::result result = execute("SELECT * FROM films ORDER BY id");
    vector<Film> films;
    for (const pqxx::row& row : result) films.push_back(readFilm(row));
    return films;
}

vector<SessionInfo> CinemaSystem::getRepertoires() {
    pqxx::result result = execute(
        "SELECT r.id, "
        "       TO_CHAR(r.date, 'DD.MM.YYYY') AS date, "
        "       r.cinema_id, "
        "       r.film_id, "
        "       TO_CHAR(r.session, 'HH24:MI') AS session, "
        "       r.price, "
        "       r.free_seats, "
        "       r.hall_number, "
        "       c.name AS cinema_name, "
        "       f.name AS film_name "
        "FROM repertoires r "
        "JOIN cinemas c ON c.id = r.cinema_id "
        "JOIN films f ON f.id = r.film_id "
        "ORDER BY r.id");
    return readSessions(result);
}

bool CinemaSystem::findCinemaById(int id, Cinema& cinema) {
    pqxx::result result = execute("SELECT * FROM cinemas WHERE id = $1", {id});
    if (result.empty()) return false;
    cinema = readCinema(result[0]);
    return true;
}

bool CinemaSystem::findFilmById(int id, Film& film) {
    pqxx::result result = execute("SELECT * FROM films WHERE id = $1", {id});
    if (result.empty()) return false;
    film = readFilm(result[0]);
    return true;
}

bool CinemaSystem::findRepertoireById(int id, Repertoire& repertoire) {
    pqxx::result result = execute("SELECT * FROM repertoires WHERE id = $1", {id});
    if (result.empty()) return false;
    repertoire = readRepertoire(result[0]);
    return true;
}

// хранимые процедуры.
// $1 - параметры, которые libpqxx передаёт отдельно от SQL.
void CinemaSystem::addCinema(const Cinema& c) {
    execute("CALL add_cinema($1, $2, $3, $4, $5, $6)",
            {c.getName(), c.getAddress(), c.getCategory(),
             c.getQuantitySeats(), c.getQuantityHalls(), c.getStatus()});
}

void CinemaSystem::updateCinema(const Cinema& c) {
    execute("CALL update_cinema($1, $2, $3, $4, $5, $6, $7)",
            {c.getId(), c.getName(), c.getAddress(), c.getCategory(),
             c.getQuantitySeats(), c.getQuantityHalls(), c.getStatus()});
}

void CinemaSystem::removeCinema(int id) {
    execute("CALL delete_cinema($1)", {id});
}

void CinemaSystem::addFilm(const Film& f) {
    execute("CALL add_film($1, $2, $3, $4::text[], $5, $6)",
            {f.getName(), f.getDirector(), f.getOperatorName(),
             f.getActors(), f.getGenre(), f.getFilmStudio()});
}

void CinemaSystem::updateFilm(const Film& f) {
    execute("CALL update_film($1, $2, $3, $4, $5::text[], $6, $7)",
            {f.getId(), f.getName(), f.getDirector(), f.getOperatorName(),
             f.getActors(), f.getGenre(), f.getFilmStudio()});
}

void CinemaSystem::removeFilm(int id) {
    execute("CALL delete_film($1)", {id});
}

void CinemaSystem::addRepertoire(const Repertoire& r) {
    execute("CALL add_repertoire($1::date, $2, $3, $4::time, $5, $6, $7)",
            {sqlDate(r.getDate()), r.getCinemaId(), r.getFilmId(),
             r.getSession(), r.getPrice(), r.getFreeSeats(), r.getHallNumber()});
}

void CinemaSystem::updateRepertoire(const Repertoire& r) {
    execute("CALL update_repertoire($1, $2::date, $3, $4, $5::time, $6, $7, $8)",
            {r.getId(), sqlDate(r.getDate()), r.getCinemaId(), r.getFilmId(),
             r.getSession(), r.getPrice(), r.getFreeSeats(), r.getHallNumber()});
}

void CinemaSystem::removeRepertoire(int id) {
    execute("CALL delete_repertoire($1)", {id});
}

// NULLIF превращает пустую дату в NULL (поиск по всем датам).
vector<SessionInfo> CinemaSystem::findCinemaSchedule(int cinemaId, const string& date) {
    return readSessions(execute(
        "SELECT * FROM find_cinema_schedule($1, NULLIF($2, '')::date)",
        {cinemaId, sqlDate(date)}));
}

vector<Cinema> CinemaSystem::findCinemasByGenre(const string& genre, const string& date) {
    pqxx::result result = execute(
        "SELECT * FROM find_cinemas_by_genre($1, NULLIF($2, '')::date)",
        {genre, sqlDate(date)});
    vector<Cinema> cinemas;
    for (const pqxx::row& row : result) cinemas.push_back(readCinema(row));
    return cinemas;
}

vector<SessionInfo> CinemaSystem::findSessions(int cinemaId, const string& date, const string& session) {
    return readSessions(execute(
        "SELECT * FROM find_sessions($1, $2::date, $3::time)",
        {cinemaId, sqlDate(date), session}));
}

vector<SessionInfo> CinemaSystem::findFilmsByDirector(const string& director, const string& date) {
    return readSessions(execute(
        "SELECT * FROM find_films_by_director($1, NULLIF($2, '')::date)",
        {director, sqlDate(date)}));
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
