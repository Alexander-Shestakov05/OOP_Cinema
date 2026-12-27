#include <iostream>
#include <windows.h>
#include "Cinema/Cinema.h"
#include "Film/Film.h"
#include "Repertoire/Repertoire.h"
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

    Repertoire repertoire1;
    repertoire1.printInfo();
    Repertoire repertoire2("27.12.2026", 1, 1, "18:30", 450, 120, 2);
    repertoire2.printInfo();
}