#pragma once
#include <string>
#include <iostream>

// ============================================================
// Lop Ticket: 1 ve = 1 ghe trong 1 don dat ve.
// Luu lai loai ghe va gia tai thoi diem mua (gia sau nay doi cung khong anh huong).
// ============================================================
class Ticket {
private:
    std::string seatCode, seatType;
    double price;
public:
    Ticket(const std::string& seatCode, const std::string& seatType, double price);

    std::string getSeatCode() const;
    std::string getSeatType() const;
    double getPrice() const;

    std::string toString() const;   // "A5:VIP:104000"
    static Ticket fromString(const std::string& s);

    friend std::ostream& operator<<(std::ostream& os, const Ticket& t);
};
