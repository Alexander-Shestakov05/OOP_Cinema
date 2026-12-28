#ifndef REPERTOIRE_H
#define REPERTOIRE_H
#include <string>

class Repertoire {
private:
    // Система восстанавливает ID при загрузке из файла.
    friend class CinemaSystem;
    static int next_id;
    int id;
    std::string date;
    int cinema_id = 0;
    int film_id = 0;
    std::string session;
    double price = 0;
    int free_seats = 0;
    int hall_number = 0;
public:
    Repertoire();

    Repertoire(const std::string& date, int cinema_id, int film_id,
    const std::string& session, double price, int free_seats, int hall_number);

    int getId() const;
    std::string getDate() const;
    int getCinemaId() const;
    int getFilmId() const;
    std::string getSession() const;
    double getPrice() const;
    int getFreeSeats() const;
    int getHallNumber() const;

    void setDate(const std::string& value);
    void setCinemaId(int value);
    void setFilmId(int value);
    void setSession(const std::string& value);
    void setPrice(double value);
    void setFreeSeats(int value);
    void setHallNumber(int value);

};


#endif