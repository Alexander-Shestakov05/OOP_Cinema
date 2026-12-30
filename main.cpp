#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <climits>
#include <cmath>
#include <stdexcept>
#include "CinemaSystem/CinemaSystem.h"

using namespace std;

namespace {
const int CINEMAS = 5;
const int FILMS = 6;
const int REPERTOIRES = 7;

struct EndInput {};
string readLine(const string& prompt, bool allowEmpty) {
    while (true) {
        cout << prompt;
        string value;
        if (!getline(cin, value)) throw EndInput{};
        size_t first = value.find_first_not_of(" \t\r");
        if (first != string::npos) {
            return value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
        }
        if (allowEmpty) return "";
        cout << "Введите непустое значение.\n";
    }
}
int readInt(const string& prompt, int minimum, int maximum) {
    while (true) {
        istringstream input(readLine(prompt, false));
        int value;
        if (input >> value) {
            input >> ws;
            if (input.eof() && value >= minimum && value <= maximum) return value;
        }
        cout << "Введите целое число в допустимом диапазоне.\n";
    }
}
double readPrice() {
    while (true) {
        string line = readLine("Цена билета (руб.): ", false);
        for (char& ch : line) if (ch == ',') ch = '.';
        istringstream input(line);
        double value;
        if (input >> value) {
            input >> ws;
            if (input.eof() && isfinite(value) && value > 0) return value;
        }
        cout << "Введите положительную цену.\n";
    }
}
string readDate(bool optional) {
    while (true) {
        string prompt = "Дата ДД.ММ.ГГГГ: ";
        if (optional) prompt = "Дата ДД.ММ.ГГГГ (Enter — все даты): ";
        string value = readLine(prompt, optional);
        if ((optional && value.empty()) || CinemaSystem::validDate(value)) return value;
        cout << "Некорректная дата.\n";
    }
}
string readTime() {
    while (true) {
        string value = readLine("Время сеанса ЧЧ:ММ: ", false);
        if (CinemaSystem::validTime(value)) return value;
        cout << "Некорректное время.\n";
    }
}
void listCinemas(CinemaSystem& system) {
    vector<Cinema> cinemas = system.getCinemas();
    if (cinemas.empty()) cout << "Кинотеатров нет.\n";
    for (const Cinema& c : cinemas) c.printInfo();
}
void listFilms(CinemaSystem& system) {
    vector<Film> films = system.getFilms();
    if (films.empty()) cout << "Фильмов нет.\n";
    for (const Film& f : films) f.printInfo();
}
void printSession(const SessionInfo& info, bool details) {
    const Repertoire& r = info.repertoire;
    cout << "ID сеанса: " << r.getId() << " | " << r.getDate() << " " << r.getSession()
         << " | " << info.cinemaName << " | зал " << r.getHallNumber()
         << " | " << info.filmName << '\n';
    if (details) {
        cout << "Свободных мест: " << r.getFreeSeats() << '\n';
        cout << "Цена билета: " << fixed << setprecision(2) << r.getPrice() << " руб.\n" << defaultfloat;
    }
    cout << endl;
}
bool listSessions(CinemaSystem& system) {
    vector<SessionInfo> sessions = system.getRepertoires();
    if (sessions.empty()) {
        cout << "Сеансов нет.\n";
        return false;
    }
    for (const SessionInfo& info : sessions) printSession(info, true);
    return true;
}
int chooseCinema(CinemaSystem& system) {
    vector<Cinema> cinemas = system.getCinemas();
    if (cinemas.empty()) { cout << "Кинотеатров нет.\n"; return 0; }
    for (const Cinema& c : cinemas) cout << c.getId() << " — " << c.getName() << '\n';
    return readInt("ID кинотеатра: ", 1, INT_MAX);
}
int chooseFilm(CinemaSystem& system) {
    vector<Film> films = system.getFilms();
    if (films.empty()) { cout << "Фильмов нет.\n"; return 0; }
    for (const Film& f : films) cout << f.getId() << " — " << f.getName() << '\n';
    return readInt("ID фильма: ", 1, INT_MAX);
}
void fillCinema(Cinema& c) {
    c.setName(readLine("Название: ", false));
    c.setAddress(readLine("Адрес: ", false));
    c.setCategory(readLine("Категория: ", false));
    c.setQuantitySeats(readInt("Общее количество мест: ", 1, INT_MAX));
    c.setQuantityHalls(readInt("Количество залов: ", 1, INT_MAX));
    c.setStatus(readLine("Состояние: ", false));
}
void fillFilm(Film& f) {
    f.setName(readLine("Название: ", false));
    f.setDirector(readLine("Режиссёр: ", false));
    f.setOperatorName(readLine("Оператор: ", false));
    int count = readInt("Количество актёров: ", 0, 10000);
    vector<string> actors;
    for (int i = 0; i < count; ++i) actors.push_back(readLine("Актёр " + to_string(i + 1) + ": ", false));
    f.setActors(actors);
    f.setGenre(readLine("Жанр: ", false));
    f.setFilmStudio(readLine("Киностудия: ", false));
}
bool fillRepertoire(Repertoire& r, CinemaSystem& system) {
    int cinemaId = chooseCinema(system);
    if (cinemaId == 0) return false;
    Cinema c;
    if (!system.findCinemaById(cinemaId, c)) {
        cout << "Кинотеатр не найден.\n";
        return false;
    }
    int filmId = chooseFilm(system);
    if (filmId == 0) return false;
    Film f;
    if (!system.findFilmById(filmId, f)) {
        cout << "Фильм не найден.\n";
        return false;
    }
    r.setCinemaId(cinemaId);
    r.setFilmId(filmId);
    r.setDate(readDate(false));
    r.setSession(readTime());
    r.setHallNumber(readInt("Номер зала: ", 1, c.getQuantityHalls()));
    r.setPrice(readPrice());
    r.setFreeSeats(readInt("Свободных мест: ", 0, c.getQuantitySeats()));
    return true;
}

// Результат остаётся на экране до выбора пользователя.
bool waitForBack(const string& destination) {
    cout << "\n------------------------------\n"
         << "1. Назад " << destination << '\n'
         << "0. Выход из программы\n";
    return readInt("Выберите действие: ", 0, 1) == 1;
}

void menu() {
    cout << "\n===== ГЛАВНОЕ МЕНЮ =====\n"
         << "1. Репертуар кинотеатра\n"
         << "2. Поиск кинотеатров по жанру\n"
         << "3. Цена билета и свободные места\n"
         << "4. Поиск фильмов по режиссёру\n"
         << "5. Управление кинотеатрами\n"
         << "6. Управление фильмами\n"
         << "7. Управление репертуаром\n"
         << "0. Выход\n";
}

void query(CinemaSystem& system, int option) {
    switch (option) {
    case 1: case 3: {
        int id = chooseCinema(system);
        if (id == 0) break;
        Cinema c;
        if (!system.findCinemaById(id, c)) { cout << "Кинотеатр не найден.\n"; break; }
        string date = readDate(option == 1);
        vector<SessionInfo> result;
        if (option == 1) {
            result = system.findCinemaSchedule(id, date);
        } else {
            result = system.findSessions(id, date, readTime());
        }
        if (result.empty()) cout << "Сеансов нет.\n";
        for (const SessionInfo& info : result) printSession(info, true);
        break;
    }
    case 2: {
        string genre = readLine("Жанр: ", false);
        vector<Cinema> result = system.findCinemasByGenre(genre, readDate(true));
        if (result.empty()) cout << "Кинотеатры не найдены.\n";
        for (const Cinema& c : result) c.printInfo();
        break;
    }
    case 4: {
        string director = readLine("Режиссёр: ", false);
        vector<SessionInfo> result = system.findFilmsByDirector(director, readDate(true));
        if (result.empty()) cout << "Фильмов этого режиссёра в репертуаре нет.\n";
        for (const SessionInfo& info : result) printSession(info, false);
        break;
    }
    }
}

// При удалении кинотеатра или фильма PostgreSQL удалит его сеансы.
bool confirmCascadeDelete() {
    cout << "Будут удалены и связанные сеансы.\n";
    return readInt("1 — удалить, 0 — отменить: ", 0, 1) == 1;
}

// Одинаковые номера действий во всех трёх подменю.
bool change(CinemaSystem& system, int table, int action) {
    switch (table) {
    case CINEMAS: {
        Cinema c;
        if (action == 2) {
            fillCinema(c);
            system.addCinema(c);
        } else {
            int id = chooseCinema(system);
            if (id == 0 || !system.findCinemaById(id, c)) return false;
            if (action == 4) {
                if (!confirmCascadeDelete()) return false;
                system.removeCinema(id);
            } else {
                fillCinema(c);
                system.updateCinema(c);
            }
        }
        return true;
    }
    case FILMS: {
        Film f;
        if (action == 2) {
            fillFilm(f);
            system.addFilm(f);
        } else {
            int id = chooseFilm(system);
            if (id == 0 || !system.findFilmById(id, f)) return false;
            if (action == 4) {
                if (!confirmCascadeDelete()) return false;
                system.removeFilm(id);
            } else {
                fillFilm(f);
                system.updateFilm(f);
            }
        }
        return true;
    }
    case REPERTOIRES: {
        Repertoire r;
        if (action == 2) {
            if (!fillRepertoire(r, system)) return false;
            system.addRepertoire(r);
        } else {
            if (!listSessions(system)) return false;
            int id = readInt("ID сеанса: ", 1, INT_MAX);
            if (action == 4) {
                system.removeRepertoire(id);
            } else {
                if (!system.findRepertoireById(id, r)) return false;
                if (!fillRepertoire(r, system)) return false;
                system.updateRepertoire(r);
            }
        }
        return true;
    }
    default: return false;
    }
}

// Возвращаем true для перехода в главное меню, false для выхода из программы.
bool manage(CinemaSystem& system, int table) {
    string heading, entity, plural;
    switch (table) {
    case CINEMAS: heading = "КИНОТЕАТРАМИ"; entity = "кинотеатр"; plural = "кинотеатры"; break;
    case FILMS: heading = "ФИЛЬМАМИ"; entity = "фильм"; plural = "фильмы"; break;
    case REPERTOIRES: heading = "РЕПЕРТУАРОМ"; entity = "сеанс"; plural = "сеансы"; break;
    default: return true;
    }

    while (true) {
        cout << "\n===== УПРАВЛЕНИЕ " << heading << " =====\n"
             << "1. Просмотреть " << plural << '\n'
             << "2. Добавить " << entity << '\n'
             << "3. Редактировать " << entity << '\n'
             << "4. Удалить " << entity << '\n'
             << "0. Назад в главное меню\n";
        int action = readInt("Выберите действие: ", 0, 4);
        if (action == 0) return true;
        try {
            if (action == 1) {
                if (table == CINEMAS) listCinemas(system);
                else if (table == FILMS) listFilms(system);
                else listSessions(system);
            } else if (change(system, table, action)) {
                cout << "Операция выполнена. Данные сохранены в PostgreSQL.\n";
            } else {
                cout << "Операция не выполнена: запись не найдена или действие отменено.\n";
            }
        } catch (const pqxx::sql_error& error) {
            // Ограничения, процедуры и триггеры БД сообщают причину ошибки.
            cerr << "Ошибка PostgreSQL: " << error.what() << '\n';
        }
        if (!waitForBack("в подменю")) return false;
    }
}
string readConfig(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Не удалось открыть файл конфигурации.");
    }

    stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}
}


int main() {
    try {
        // Пароль libpq получит из PGPASSWORD или файла pgpass.conf.
        CinemaSystem system(readConfig(".env"));
        cout << "Подключение к PostgreSQL установлено.\n";

        while (true) {
            menu();
            int option = readInt("Выберите действие: ", 0, 7);
            if (option == 0) break;
            if (option <= 4) {
                try {
                    query(system, option);
                } catch (const pqxx::sql_error& error) {
                    cerr << error.what() << '\n';
                }
                if (!waitForBack("в главное меню")) break;
            } else {
                if (!manage(system, option)) break;
            }
        }
    } catch (const EndInput&) {
        cout << "\nВвод завершён.\n";
    } catch (const exception& error) {
        cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    cout << "До свидания!\n";
    return 0;
}
