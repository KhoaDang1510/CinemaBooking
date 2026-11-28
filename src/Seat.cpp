#include "Seat.h"

Seat::Seat(const std::string& code, int row, int col)
    : code(code), row(row), col(col) {}

std::string Seat::getCode() const { return code; }
int Seat::getRow() const { return row; }
int Seat::getCol() const { return col; }

std::ostream& operator<<(std::ostream& os, const Seat& s) {
    os << s.code << " (" << s.getType() << ")";
    return os;
}

// Ghe thuong: gia goc
double StandardSeat::getPrice(double base) const { return base; }
std::string StandardSeat::getType() const { return "Thuong"; }

// Ghe VIP: +30%
double VipSeat::getPrice(double base) const { return base * 1.3; }
std::string VipSeat::getType() const { return "VIP"; }

// Ghe doi: 2 nguoi, giam 10%
double CoupleSeat::getPrice(double base) const { return base * 2 * 0.9; }
std::string CoupleSeat::getType() const { return "Doi"; }