#pragma once
#include "Seat.h"
#include <string>
#include <vector>
#include <memory>

// ============================================================
// Lop Room (phong chieu): quan he HOP THANH voi Seat.
// Phong tu tao ra cac ghe cua minh va so huu chung (unique_ptr):
// phong bi xoa thi ghe cung bi xoa theo.
// ============================================================
class Room {
private:
    std::string id, name;
    int rows, cols;
    std::vector<std::unique_ptr<Seat>> seats;   // luu con tro de giu da hinh

    void buildSeats();   // sinh so do ghe theo quy tac
public:
    Room(const std::string& id, const std::string& name, int rows, int cols);

    // Khong cho sao chep (vi so huu ghe), nhung cho phep di chuyen
    Room(const Room&) = delete;
    Room& operator=(const Room&) = delete;
    Room(Room&&) = default;
    Room& operator=(Room&&) = default;

    std::string getId() const;
    std::string getName() const;
    int getRows() const;
    int getCols() const;
    int getSeatCount() const;

    const std::vector<std::unique_ptr<Seat>>& getSeats() const;
    const Seat* findSeat(const std::string& code) const;   // nullptr neu khong co

    std::string toLine() const;   // "R01|Phong 1|8|10"
    static Room fromLine(const std::string& line);
};
