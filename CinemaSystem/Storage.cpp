#include "CinemaSystem.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <climits>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <stdexcept>

using namespace std;

namespace {
// Проверяем первую строку (заголовок формата).
void checkHeader(ifstream& in, const string& path, const string& expected) {
    string header;
    if (!getline(in, header)) throw runtime_error("Не удалось прочитать " + path);
    if (!header.empty() && header.back() == '\r') header.pop_back();
    if (header != expected) throw runtime_error("Неверный формат " + path);
}
void rowError(const string& path, int lineNumber) {
    throw runtime_error(path + ": ошибка в строке " + to_string(lineNumber));
}
bool finished(istream& row) {
    row >> ws;
    return row.eof() && !row.bad();
}
bool validId(int id) {
    return id > 0 && id < INT_MAX - 1;
}
void checkRead(const ifstream& in, const string& path) {
    if (!in.eof() || in.bad()) throw runtime_error("Ошибка чтения " + path);
}

// Открываем временный файл, не перезаписывая данные и старые резервные копии.
void openTemporary(ofstream& out, const string& path, const string& header) {
    ifstream temp(path + ".tmp");
    ifstream backup(path + ".bak");
    if (temp.is_open() || backup.is_open())
        throw runtime_error("Проверьте оставшиеся .tmp/.bak: " + path);
    // В приложении файл уже существовал при загрузке.
    ifstream original(path);
    checkHeader(original, path, header);
    original.close();
    out.open(path + ".tmp");
    if (!out) throw runtime_error("Не удалось создать временный файл: " + path);
    out << header << '\n' << setprecision(DBL_DECIMAL_DIG);
}

// Заменяем один файл после успешной записи. Старый файл сохраняем в .bak,
// пока новый не будет установлен. Это работает и в Windows, где rename
// обычно не заменяет уже существующий файл.
void finishSave(ofstream& out, const string& path) {
    out.close();
    string temp = path + ".tmp";
    string backup = path + ".bak";
    if (!out) {
        remove(temp.c_str());
        throw runtime_error("Ошибка записи: " + path);
    }
    if (rename(path.c_str(), backup.c_str()) != 0) {
        remove(temp.c_str());
        throw runtime_error("Не удалось сохранить резервную копию: " + path);
    }
    if (rename(temp.c_str(), path.c_str()) != 0) {
        if (rename(backup.c_str(), path.c_str()) != 0)
            throw runtime_error("Не удалось восстановить исходный файл. Проверьте " + backup);
        remove(temp.c_str());
        throw runtime_error("Не удалось заменить файл: " + path);
    }
    // Если очистка не удалась, данные уже сохранены, но .bak нужно убрать вручную.
    if (remove(backup.c_str()) != 0)
        throw runtime_error("Данные записаны, но не удалена резервная копия: " + backup);
}
}

// Для каждой сущности обычная функция чтения, без шаблонов и лямбда-функций.
int CinemaSystem::loadCinemas(const string& path) {
    ifstream in(path);
    checkHeader(in, path, "CINEMAS 1");
    int maxId = 0;
    int lineNumber = 1;
    string line;
    while (getline(in, line)) {
        lineNumber++;
        istringstream row(line);
        int id, seats, halls;
        string name, address, category, status;
        if (!(row >> id >> quoted(name) >> quoted(address) >> quoted(category)
            >> seats >> halls >> quoted(status))
            || !finished(row) || !validId(id) || seats <= 0 || halls <= 0)
            rowError(path, lineNumber);

        Cinema c(name, address, category, seats, halls, status);
        c.id = id; // Доступ через friend; восстанавливаем сохраненный ключ.
        if (!addCinema(c)) rowError(path, lineNumber);
        if (id > maxId) maxId = id;
    }
    checkRead(in, path);
    return maxId;
}

int CinemaSystem::loadFilms(const string& path) {
    ifstream in(path);
    checkHeader(in, path, "FILMS 1");
    int maxId = 0;
    int lineNumber = 1;
    string line;
    while (getline(in, line)) {
        lineNumber++;
        istringstream row(line);
        int id, count;
        string name, director, operatorName, genre, studio;
        if (!(row >> id >> quoted(name) >> quoted(director) >> quoted(operatorName)
            >> quoted(genre) >> quoted(studio) >> count)
            || !validId(id) || count < 0 || count > 10000)
            rowError(path, lineNumber);
        vector<string> actors(count);
        for (string& actor : actors) {
            if (!(row >> quoted(actor))) rowError(path, lineNumber);
        }
        if (!finished(row)) rowError(path, lineNumber);

        Film f(name, director, operatorName, actors, genre, studio);
        f.id = id;
        if (!addFilm(f)) rowError(path, lineNumber);
        if (id > maxId) maxId = id;
    }
    checkRead(in, path);
    return maxId;
}

int CinemaSystem::loadRepertoires(const string& path) {
    ifstream in(path);
    checkHeader(in, path, "REPERTOIRES 1");
    int maxId = 0;
    int lineNumber = 1;
    string line;
    while (getline(in, line)) {
        lineNumber++;
        istringstream row(line);
        int id, cinema, film, seats, hall;
        double price;
        string date, time;
        if (!(row >> id >> quoted(date) >> cinema >> film >> quoted(time) >> price >> seats >> hall)
            || !finished(row) || !validId(id) || !isfinite(price) || price <= 0 || seats < 0)
            rowError(path, lineNumber);

        Repertoire r(date, cinema, film, time, price, seats, hall);
        r.id = id;
        if (!addRepertoire(r)) rowError(path, lineNumber);
        if (id > maxId) maxId = id;
    }
    checkRead(in, path);
    return maxId;
}

bool CinemaSystem::loadData(const string& directory, string& error) {
    error.clear();
    CinemaSystem loaded;
    int oldCinema = Cinema::next_id;
    int oldFilm = Film::next_id;
    int oldRepertoire = Repertoire::next_id;
    try {
        int maxCinema = loaded.loadCinemas(directory + "/cinemas.txt");
        int maxFilm = loaded.loadFilms(directory + "/films.txt");
        int maxRepertoire = loaded.loadRepertoires(directory + "/repertoires.txt");

        // Заменяем коллекции только после успешной загрузки всех трех файлов.
        cinemas.swap(loaded.cinemas);
        films.swap(loaded.films);
        repertoires.swap(loaded.repertoires);
        Cinema::next_id = oldCinema;
        Film::next_id = oldFilm;
        Repertoire::next_id = oldRepertoire;
        if (maxCinema >= Cinema::next_id) Cinema::next_id = maxCinema + 1;
        if (maxFilm >= Film::next_id) Film::next_id = maxFilm + 1;
        if (maxRepertoire >= Repertoire::next_id) Repertoire::next_id = maxRepertoire + 1;
        return true;
    } catch (const exception& e) {
        Cinema::next_id = oldCinema;
        Film::next_id = oldFilm;
        Repertoire::next_id = oldRepertoire;
        error = e.what();
        return false;
    }
}

void CinemaSystem::saveCinemas(const string& directory) const {
    string path = directory + "/cinemas.txt";
    ofstream out;
    openTemporary(out, path, "CINEMAS 1");
    for (const Cinema& c : cinemas) {
        out << c.getId() << ' ' << quoted(c.getName()) << ' ' << quoted(c.getAddress()) << ' '
            << quoted(c.getCategory()) << ' ' << c.getQuantitySeats() << ' ' << c.getQuantityHalls()
            << ' ' << quoted(c.getStatus()) << '\n';
    }
    finishSave(out, path);
}

void CinemaSystem::saveFilms(const string& directory) const {
    string path = directory + "/films.txt";
    ofstream out;
    openTemporary(out, path, "FILMS 1");
    for (const Film& f : films) {
        out << f.getId() << ' ' << quoted(f.getName()) << ' ' << quoted(f.getDirector()) << ' '
            << quoted(f.getOperatorName()) << ' ' << quoted(f.getGenre()) << ' ' << quoted(f.getFilmStudio())
            << ' ' << f.getActors().size();
        for (const string& actor : f.getActors()) out << ' ' << quoted(actor);
        out << '\n';
    }
    finishSave(out, path);
}

void CinemaSystem::saveRepertoires(const string& directory) const {
    string path = directory + "/repertoires.txt";
    ofstream out;
    openTemporary(out, path, "REPERTOIRES 1");
    for (const Repertoire& r : repertoires) {
        out << r.getId() << ' ' << quoted(r.getDate()) << ' ' << r.getCinemaId() << ' ' << r.getFilmId()
            << ' ' << quoted(r.getSession()) << ' ' << r.getPrice() << ' ' << r.getFreeSeats()
            << ' ' << r.getHallNumber() << '\n';
    }
    finishSave(out, path);
}
