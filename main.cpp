#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

class Cinema {
private:
    static int next_id;
    int id = 0;
    string name;
    string address;
    string category;
    int quantity_seats = 0;
    int quantity_halls = 0;
    string status;
public:
    // конструкторы
    Cinema() : id(next_id++) {}

    Cinema(const string& name, const string& address, const string& category, 
        int quantity_seats, int quantity_halls, const string& status) : 
        id(next_id++),
        name(name), 
        address(address), 
        category(category), 
        quantity_seats(quantity_seats), 
        quantity_halls(quantity_halls), 
        status(status) {}
        
    // геттеры
    int getId() const {return id; }
    string getName() const { return name; }
    string getAddress() const { return address; }
    string getCategory() const { return category; }
    int getQuantitySeats() const { return quantity_seats; }
    int getQuantityHalls() const { return quantity_halls; }
    string getStatus() const { return status; }

    //сеттеры
    

    void setQuantitySeats(int value) {
        if (value > 0) {
            quantity_seats = value;
        }
    }

    void setQuantityHalls(int value) {
        if (value > 0) {
            quantity_halls = value;
        }
    }



};

int Cinema::next_id = 1;


int main() {
    Cinema cinema1;
    Cinema cinema2("Кинотеатр 1", "ул. Усова 21/2", "Семейный", 150, 5, "Открыт");
    Cinema cinema3;

    
    cout << cinema1.getId() << endl;
    cout << cinema2.getId() << endl;
    cout << cinema3.getId() << endl;

}