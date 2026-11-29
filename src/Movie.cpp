#include "Movie.h"
#include "TextUtil.h"
#include <stdexcept>

Movie::Movie(const std::string& id, const std::string& title, const std::string& genre,
             int duration, const std::string& description,
             const std::string& poster)
    : id(id) {
    text::check(id, "Ma phim");
    setTitle(title);
    setGenre(genre);
    setDuration(duration);
    setDescription(description);
    setPoster(poster);
}

std::string Movie::getId() const { return id; }
std::string Movie::getTitle() const { return title; }
std::string Movie::getGenre() const { return genre; }
std::string Movie::getDescription() const { return description; }
int Movie::getDuration() const { return duration; }
std::string Movie::getPoster() const { return poster; }

std::vector<std::string> Movie::getGenreList() const {
    std::vector<std::string> list;
    for (const auto& g : text::split(genre, ',')) {
        std::string t = text::trim(g);
        if (!t.empty()) list.push_back(t);
    }
    return list;
}

bool Movie::hasGenre(const std::string& g) const {
    for (const auto& item : getGenreList())
        if (item == g) return true;
    return false;
}

void Movie::setTitle(const std::string& t) {
    text::check(t, "Ten phim");
    title = t;
}

void Movie::setGenre(const std::string& g) {
    text::check(g, "The loai");
    genre = g;
}

void Movie::setDescription(const std::string& d) {
    text::check(d, "Mo ta", true);
    description = d;
}

void Movie::setDuration(int d) {
    if (d <= 0 || d > 600) throw std::invalid_argument("Thoi luong phim phai tu 1 den 600 phut");
    duration = d;
}

// Poster: ten file anh trong web/posters (VD "dune.jpg") hoac link https://...
void Movie::setPoster(const std::string& p) {
    text::check(p, "Poster", true);
    poster = p;
}

std::string Movie::toLine() const {
    return id + "|" + title + "|" + genre + "|" + std::to_string(duration) + "|" + description + "|" + poster;
}

Movie Movie::fromLine(const std::string& line) {
    auto p = text::split(line, '|');
    if (p.size() < 4) throw std::runtime_error("Dong du lieu phim bi loi: " + line);
    return Movie(p[0], p[1], p[2], std::stoi(p[3]), p.size() > 4 ? p[4] : "",
                 p.size() > 5 ? p[5] : "");
}

std::ostream& operator<<(std::ostream& os, const Movie& m) {
    return os << m.title << " (" << m.duration << " phut)";
}
