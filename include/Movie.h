#pragma once
#include <string>
#include <iostream>
#include <vector>

// ============================================================
// Lop Movie: the hien DONG GOI - thuoc tinh private,
// setter kiem tra du lieu truoc khi gan.
// ============================================================
class Movie {
private:
    std::string id, title, genre, description, poster;
    int duration = 0;   // phut
public:
    Movie() = default;
    Movie(const std::string& id, const std::string& title, const std::string& genre,
          int duration, const std::string& description = "",
          const std::string& poster = "");

    std::string getId() const;
    std::string getTitle() const;
    std::string getGenre() const;
    std::string getDescription() const;
    int getDuration() const;
    std::string getPoster() const;

    // Mot phim co the thuoc nhieu the loai, ngan cach bang dau phay:
    // "Hanh dong, Phieu luu" -> {"Hanh dong", "Phieu luu"}
    std::vector<std::string> getGenreList() const;
    bool hasGenre(const std::string& g) const;

    void setTitle(const std::string& t);
    void setGenre(const std::string& g);
    void setDescription(const std::string& d);
    void setDuration(int d);   // kiem tra d > 0
    void setPoster(const std::string& p);

    // Doc/ghi 1 dong file: "M01|Dune|Vien tuong|166|Mo ta...|dune.jpg"
    std::string toLine() const;
    static Movie fromLine(const std::string& line);

    friend std::ostream& operator<<(std::ostream& os, const Movie& m);
};
