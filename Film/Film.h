#ifndef FILM_H
#define FILM_H
#include <string>
#include <vector>


class Film {
private:
    // Система восстанавливает ID при загрузке из файла.
    friend class CinemaSystem;
    static int next_id;
    int id;
    std::string name;
    std::string director;
    std::string operator_name;
    std::vector<std::string> actors;
    std::string genre;
    std::string film_studio;

public:
    Film();

    Film(const std::string& name, const std::string& director, const std::string& operator_name,
        const std::vector<std::string>& actors, const std::string& genre, const std::string& film_studio);

    int getId() const;
    std::string getName() const;
    std::string getDirector() const;
    std::string getOperatorName() const;
    const std::vector<std::string>& getActors() const;
    std::string getGenre() const;
    std::string getFilmStudio() const;

    void setName(const std::string& value);
    void setDirector(const std::string& value);
    void setOperatorName(const std::string& value);
    void setActors(const std::vector<std::string>& value);
    void setGenre(const std::string& value);
    void setFilmStudio(const std::string& value);

    void printInfo() const;

};


#endif 