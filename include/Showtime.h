#pragma once
#include "Movie.h"
#include "Room.h"
#include "DateTime.h"
#include <string>
#include <set>

// ============================================================
// Lop Showtime (suat chieu): quan he KET HOP voi Movie va Room.
// Suat chieu chi "tham chieu" toi phim va phong (con tro thuong),
// khong so huu chung: xoa suat chieu thi phim va phong van con.
// ============================================================
class Showtime {
private:
    std::string id;
    const Movie* movie;
    const Room* room;
    DateTime start;
    double basePrice;
    std::set<std::string> bookedSeats;   // ma cac ghe da ban

public:
    static const int CLEANUP_MINUTES = 15;   // thoi gian don phong giua 2 suat

    Showtime(const std::string& id, const Movie* movie, const Room* room,
             const DateTime& start, double basePrice);

    std::string getId() const;
    const Movie* getMovie() const;
    const Room* getRoom() const;
    DateTime getStart() const;
    DateTime getEnd() const;   // = gio bat dau + thoi luong phim
    double getBasePrice() const;

    bool isBooked(const std::string& seatCode) const;
    void bookSeat(const std::string& seatCode);      // nem loi neu ghe khong ton tai / da ban
    void releaseSeat(const std::string& seatCode);   // tra ghe khi huy ve
    int getAvailableCount() const;

    // 2 suat cung phong co bi chong gio khong (tinh ca thoi gian don phong)
    bool overlaps(const Showtime& other) const;

    bool operator<(const Showtime& other) const;   // sap xep theo gio chieu

    std::string toLine() const;   // "ST01|M01|R01|2026-12-05 19:30|80000"
};
