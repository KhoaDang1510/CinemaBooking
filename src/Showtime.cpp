#include "Showtime.h"
#include <stdexcept>
#include <sstream>

Showtime::Showtime(const std::string& id, const Movie* movie, const Room* room,
                   const DateTime& start, double basePrice)
    : id(id), movie(movie), room(room), start(start), basePrice(basePrice) {
    if (!movie || !room) throw std::invalid_argument("Suat chieu phai co phim va phong");
    if (basePrice <= 0) throw std::invalid_argument("Gia ve phai lon hon 0");
}

std::string Showtime::getId() const { return id; }
const Movie* Showtime::getMovie() const { return movie; }
const Room* Showtime::getRoom() const { return room; }
DateTime Showtime::getStart() const { return start; }
DateTime Showtime::getEnd() const { return start + movie->getDuration(); }
double Showtime::getBasePrice() const { return basePrice; }

bool Showtime::isBooked(const std::string& seatCode) const {
    return bookedSeats.count(seatCode) > 0;
}

void Showtime::bookSeat(const std::string& seatCode) {
    if (!room->findSeat(seatCode))
        throw std::invalid_argument("Ghe " + seatCode + " khong ton tai");
    if (isBooked(seatCode))
        throw std::runtime_error("Ghe " + seatCode + " da co nguoi dat");
    bookedSeats.insert(seatCode);
}

void Showtime::releaseSeat(const std::string& seatCode) {
    bookedSeats.erase(seatCode);
}

int Showtime::getAvailableCount() const {
    return room->getSeatCount() - static_cast<int>(bookedSeats.size());
}

bool Showtime::overlaps(const Showtime& other) const {
    if (room != other.room) return false;
    DateTime myEnd = getEnd() + CLEANUP_MINUTES;
    DateTime otherEnd = other.getEnd() + CLEANUP_MINUTES;
    // Hai khoang [start, end) giao nhau khi: start1 < end2 va start2 < end1
    return start < otherEnd && other.start < myEnd;
}

bool Showtime::operator<(const Showtime& other) const {
    return start < other.start;
}

std::string Showtime::toLine() const {
    std::ostringstream oss;
    oss << id << '|' << movie->getId() << '|' << room->getId() << '|'
        << start.toString() << '|' << static_cast<long long>(basePrice);
    return oss.str();
}
