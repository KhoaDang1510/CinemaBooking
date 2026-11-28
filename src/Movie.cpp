#include "Movie.h"
#include <sstream>
#include <stdexcept>

Movie::Movie(const std::string& id, const std::string& title,
             const std::string& genre, int duration)
    : id(id), title(title), genre(genre) {
    setDuration(duration);
}

std::string Movie::getId() const { return id; }
std::string Movie::getTitle() const { return title; }
std::string Movie::getGenre() const { return genre; }
int Movie::getDuration() const { return duration; }

void Movie::setTitle(const std::string& t) {
    if (t.empty()) throw std::invalid_argument("Ten phim khong duoc rong");
    title = t;
}

void Movie::setDuration(int d) {
    if (d <= 0) throw std::invalid_argument("Thoi luong phai > 0");
    duration = d;
}

std::string Movie::toLine() const {
    return id + "|" + title + "|" + genre + "|" + std::to_string(duration);
}

Movie Movie::fromLine(const std::string& line) {
    std::stringstream ss(line);
    std::string id, title, genre, dur;
    std::getline(ss, id, '|');
    std::getline(ss, title, '|');
    std::getline(ss, genre, '|');
    std::getline(ss, dur, '|');
    return Movie(id, title, genre, std::stoi(dur));
}

std::ostream& operator<<(std::ostream& os, const Movie& m) {
    return os << m.title << " (" << m.duration << " phut)";
}