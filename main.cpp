#include <iostream>
#include <windows.h>
#include "Cinema/Cinema.h"
#include "Film/Film.h"
#include "Repertoire/Repertoire.h"
#include "CinemaSystem/CinemaSystem.h"
#include <vector>

using namespace std;


int main() {
    Cinema cinema1("Кинотеатр 3", "ул. Усова 21/1", "Семейный", 160, 5, "Открыт");
    Cinema cinema2("Кинотеатр 1", "ул. Усова 21/2", "Семейный", 150, 5, "Открыт");
    Cinema cinema3("Кинотеатр 2", "ул. Усова 21/3", "Семейный", 150, 5, "Открыт");

    cinema1.printInfo();
    cinema2.printInfo();
    cinema3.printInfo();

    Film film1;
    film1.printInfo();
    Film film2("Начало", "Кристофер Нолан", "Уолли Пфистер", {"Леонардо Ди Каприо", "Сергей Бурунов" }, "Фантастика", "Warner Bros.");
    film2.printInfo();

    Repertoire repertoire1("28.12.2026", cinema1.getId(), film1.getId(), "18:30", 450.0, 100, 2);
    repertoire1.printInfo();
    Repertoire repertoire2("28.12.2026", 999, film1.getId(), "20:30", 500.0, 80, 1);
    repertoire2.printInfo();
    Repertoire repertoire3("28.12.2026", cinema1.getId(), 999, "21:30", 600.0, 50, 1);
    repertoire3.printInfo();

    CinemaSystem system;
    system.addCinema(cinema1);
    system.addCinema(cinema2);
    system.addCinema(cinema3);

    for (const Cinema& cinema : system.getCinemas()){
        cinema.printInfo();
    }

    system.addFilm(film1);
    system.addFilm(film2);

    for (const Film& film : system.getFilms()){
        film.printInfo();
    }

    system.addRepertoire(repertoire1);
    system.addRepertoire(repertoire2);
    system.addRepertoire(repertoire3);

    for (const Repertoire& repertoire : system.getRepertoires()){
        repertoire.printInfo();
    }

    cout << system.getRepertoires().size() << endl;

    const Cinema* foundCinema = system.findCinemaById(cinema1.getId());
    if (foundCinema != nullptr) {
        cout << (*foundCinema).getName() << endl;
    }
    else{
        cout << "Кинотеатра нет" << endl;
    }
    
    
}