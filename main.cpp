#include <iostream>
#include <iomanip>
#include <sstream>
#include <climits>
#include <cmath>
#include <stdexcept>
#include "CinemaSystem/CinemaSystem.h"

using namespace std;

// setlocale(LC_ALL, "");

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
        string line = readLine("Цена билета (): ", false);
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
void listCinemas(const CinemaSystem& system) {
    if (system.getCinemas().empty()) cout << "Кинотеатров нет.\n";
    for (const Cinema& c : system.getCinemas()) c.printInfo();
}
void listFilms(const CinemaSystem& system) {
    if (system.getFilms().empty()) cout << "Фильмов нет.\n";
    for (const Film& f : system.getFilms()) f.printInfo();
}
void printSession(const CinemaSystem& system, const Repertoire& r, bool details) {
    const Cinema* c = system.findCinemaById(r.getCinemaId());
    const Film* f = system.findFilmById(r.getFilmId());
    string cinemaName = "Неизвестный кинотеатр";
    string filmName = "Неизвестный фильм";
    if (c != nullptr) cinemaName = (*c).getName();
    if (f != nullptr) filmName = (*f).getName();
    cout << "ID сеанса: " << r.getId() << " | " << r.getDate() << " " << r.getSession()
         << " | " << cinemaName << " | зал " << r.getHallNumber()
         << " | " << filmName << '\n';
    if (details) {
        cout << "Свободных мест: " << r.getFreeSeats() << '\n';
        cout << "Цена билета: " << fixed << setprecision(2) << r.getPrice() << " руб.\n" << defaultfloat;
    }
    cout << endl;
}
void listSessions(const CinemaSystem& system) {
    if (system.getRepertoires().empty()) cout << "Сеансов нет.\n";
    for (const Repertoire& r : system.getRepertoires()) printSession(system, r, true);
}
int chooseCinema(const CinemaSystem& system) {
    for (const Cinema& c : system.getCinemas()) cout << c.getId() << " — " << c.getName() << '\n';
    return readInt("ID кинотеатра: ", 1, INT_MAX);
}
int chooseFilm(const CinemaSystem& system) {
    for (const Film& f : system.getFilms()) cout << f.getId() << " — " << f.getName() << '\n';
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
bool fillRepertoire(Repertoire& r, const CinemaSystem& system) {
    if (system.getCinemas().empty() || system.getFilms().empty()) {
        cout << "Сначала добавьте кинотеатр и фильм.\n";
        return false;
    }
    int cinemaId = chooseCinema(system);
    const Cinema* c = system.findCinemaById(cinemaId);
    if (!c) { cout << "Кинотеатр не найден.\n"; return false; }
    int filmId = chooseFilm(system);
    if (!system.findFilmById(filmId)) { cout << "Фильм не найден.\n"; return false; }
    r.setCinemaId(cinemaId);
    r.setFilmId(filmId);
    r.setDate(readDate(false));
    r.setSession(readTime());
    r.setHallNumber(readInt("Номер зала: ", 1, c->getQuantityHalls()));
    r.setPrice(readPrice());
    r.setFreeSeats(readInt("Свободных мест: ", 0, c->getQuantitySeats()));
    return true;
}
// Очистка экрана при переходе между меню и результатом.
void clearScreen() {
    // ANSI-команды: очистить экран, поставить курсор в начало.
    // cout << "\033[2J\033[H" << flush;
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

void query(const CinemaSystem& system, int option) {
    switch (option) {
    case 1: case 3: {
        int id = chooseCinema(system);
        if (!system.findCinemaById(id)) { cout << "Кинотеатр не найден.\n"; break; }
        string date = readDate(option == 1);
        vector<const Repertoire*> result;
        if (option == 1) {
            result = system.findCinemaSchedule(id, date);
        } else {
            result = system.findSessions(id, date, readTime());
        }
        if (result.empty()) cout << "Сеансов нет.\n";
        for (const Repertoire* r : result) printSession(system, *r, true);
        break;
    }
    case 2: {
        string genre = readLine("Жанр: ", false);
        vector<const Cinema*> result = system.findCinemasByGenre(genre, readDate(true));
        if (result.empty()) cout << "Кинотеатры не найдены.\n";
        for (const Cinema* c : result) (*c).printInfo();
        break;
    }
    case 4: {
        string director = readLine("Режиссёр: ", false);
        vector<const Repertoire*> result = system.findFilmsByDirector(director, readDate(true));
        if (result.empty()) cout << "Фильмов этого режиссёра в репертуаре нет.\n";
        for (const Repertoire* r : result) printSession(system, *r, false);
        break;
    }
    }
}

// одинаковые номера действий во всех трёх подменю.
bool mutate(CinemaSystem& system, int table, int action) {
    switch (table) {
    case CINEMAS: {
        if (action == 2) {
            Cinema c; fillCinema(c); return system.addCinema(c);
        }
        int id = chooseCinema(system);
        if (action == 4) return system.removeCinema(id);
        const Cinema* c = system.findCinemaById(id);
        if (!c) return false;
        Cinema copy = *c; fillCinema(copy); return system.updateCinema(copy);
    }
    case FILMS: {
        if (action == 2) {
            Film f; fillFilm(f); return system.addFilm(f);
        }
        int id = chooseFilm(system);
        if (action == 4) return system.removeFilm(id);
        const Film* f = system.findFilmById(id);
        if (!f) return false;
        Film copy = *f; fillFilm(copy); return system.updateFilm(copy);
    }
    case REPERTOIRES: {
        if (action == 2) {
            Repertoire r; return fillRepertoire(r, system) && system.addRepertoire(r);
        }
        listSessions(system);
        int id = readInt("ID сеанса: ", 1, INT_MAX);
        if (action == 4) return system.removeRepertoire(id);
        const Repertoire* r = system.findRepertoireById(id);
        if (!r) return false;
        Repertoire copy = *r;
        return fillRepertoire(copy, system) && system.updateRepertoire(copy);
    }
    default: return false;
    }
}

// Возвращаем true для перехода в главное меню, false для выхода из программы.
bool manage(CinemaSystem& system, int table, const string& directory) {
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
        clearScreen();
        if (action == 0) return true;
        if (action == 1) {
            if (table == CINEMAS) listCinemas(system);
            else if (table == FILMS) listFilms(system);
            else listSessions(system);
        } else if (!mutate(system, table, action)) {
            if (action == 4 && table != REPERTOIRES)
                cout << "Удаление невозможно: объект не найден или связан с сеансами. Сначала удалите связанные сеансы.\n";
            else cout << "Операция отклонена: проверьте ID, значения, вместимость и занятость зала.\n";
        } else {
            if (table == CINEMAS) system.saveCinemas(directory);
            else if (table == FILMS) system.saveFilms(directory);
            else system.saveRepertoires(directory);
            cout << "Операция выполнена. Данные сохранены.\n";
        }
        if (!waitForBack("в подменю")) return false;
        clearScreen();
    }
}
}

int main() {
    
    string directory = "data";
    CinemaSystem system;
    string error;
    if (!system.loadData(directory, error)) {
        cerr << "Данные не загружены: " << error << "\nФайлы не изменены. Проверьте путь к data.\n";
        return 1;
    }
    cout << "Данные загружены: " << system.getCinemas().size() << " кинотеатров, "
         << system.getFilms().size() << " фильмов, " << system.getRepertoires().size() << " сеансов.\n";
    try {
        while (true) {
            menu();
            int option = readInt("Выберите действие: ", 0, 7);
            if (option == 0) break;
            clearScreen();
            if (option <= 4) {
                query(system, option);
                if (!waitForBack("в главное меню")) break;
                clearScreen();
            } else {
                if (!manage(system, option, directory)) break;
            }
        }
    } catch (const EndInput&) {
        cout << "\nВвод завершён.\n";
    } catch (const runtime_error& error) {
        cerr << error.what() << '\n';
        return 1;
    }
    cout << "До свидания!\n";
    return 0;
}
