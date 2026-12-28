#ifndef CINEMA_H
#define CINEMA_H
#include <string>

class Cinema {
private:
    // Система восстанавливает ID при загрузке из файла.
    friend class CinemaSystem;
    static int next_id;
    int id;
    std::string name;
    std::string address;
    std::string category;
    int quantity_seats = 0;
    int quantity_halls = 0;
    std::string status;
public:
    // конструкторы
    Cinema();

    Cinema(const std::string& name, const std::string& address, const std::string& category, 
        int quantity_seats, int quantity_halls, const std::string& status);
        
    // геттеры
    int getId() const;
    std::string getName() const;
    std::string getAddress() const;
    std::string getCategory() const;
    int getQuantitySeats() const;
    int getQuantityHalls() const;
    std::string getStatus() const;

    //сеттеры
    void setName(const std::string& value);
    void setAddress(const std::string& value);
    void setCategory(const std::string& value);
    void setQuantitySeats(int value);
    void setQuantityHalls(int value);
    void setStatus(const std::string& value);

    void printInfo() const;

};

#endif