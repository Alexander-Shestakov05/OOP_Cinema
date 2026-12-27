#include <iostream>
#include <windows.h>
#include "Cinema.h"

using namespace std;


int main() {
    Cinema cinema1("Кинотеатр 3", "ул. Усова 21/1", "Семейный", 160, 5, "Открыт");
    Cinema cinema2("Кинотеатр 1", "ул. Усова 21/2", "Семейный", 150, 5, "Открыт");
    Cinema cinema3("Кинотеатр 2", "ул. Усова 21/3", "Семейный", 150, -5, "Открыт");

    
    cout << cinema1.getId() << endl;
    cout << cinema2.getId() << endl;
    cout << cinema3.getId() << endl;

    cinema1.setName("Кинотеатр 3");
    cinema2.setName("Кинотеатр 2");
    cinema3.setName("Кинотеатр 1");

    cout << cinema1.getId() << endl;
    cout << cinema2.getId() << endl;
    cout << cinema3.getId() << endl;

}