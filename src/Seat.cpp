#include "Seat.h"
#include <stdexcept>

Seat::Seat(const std::string& code, int row, int col)
    : code(code), row(row), col(col) {}

std::string Seat::getCode() const { return code; }
int Seat::getRow() const { return row; }
int Seat::getCol() const { return col; }
int Seat::getCapacity() const { return 1; }

std::unique_ptr<Seat> Seat::create(const std::string& type,
                                   const std::string& code, int row, int col) {
    if (type == "VIP")    return std::make_unique<VipSeat>(code, row, col);
    if (type == "Doi")    return std::make_unique<CoupleSeat>(code, row, col);
    if (type == "Thuong") return std::make_unique<StandardSeat>(code, row, col);
    throw std::invalid_argument("Loai ghe khong hop le: " + type);
}

bool Seat::operator==(const Seat& other) const { return code == other.code; }

std::ostream& operator<<(std::ostream& os, const Seat& s) {
    // getType() la ham ao -> goi dung phien ban cua lop con (lien ket dong)
    return os << s.code << " (" << s.getType() << ")";
}

// Ghe thuong: gia goc
double StandardSeat::getPrice(double base) const { return base; }
std::string StandardSeat::getType() const { return "Thuong"; }

// Ghe VIP: +30%
double VipSeat::getPrice(double base) const { return base * 1.3; }
std::string VipSeat::getType() const { return "VIP"; }

// Ghe doi: cho 2 nguoi, giam 10% so voi mua 2 ghe thuong
double CoupleSeat::getPrice(double base) const { return base * 2 * 0.9; }
std::string CoupleSeat::getType() const { return "Doi"; }
int CoupleSeat::getCapacity() const { return 2; }
