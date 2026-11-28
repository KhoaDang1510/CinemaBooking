#pragma once
#include <string>
#include <iostream>

class Movie {
private:
    std::string id, title, genre;
    int duration = 0;   // phut
public:
    Movie() = default;
    Movie(const std::string& id, const std::string& title,
          const std::string& genre, int duration);

    std::string getId() const;
    std::string getTitle() const;
    std::string getGenre() const;
    int getDuration() const;

    void setTitle(const std::string& t);
    void setDuration(int d);   // kiem tra d > 0

    // Doc/ghi 1 dong file: "M01|Dune|Vien tuong|166"
    std::string toLine() const;
    static Movie fromLine(const std::string& line);

    friend std::ostream& operator<<(std::ostream& os, const Movie& m);
};