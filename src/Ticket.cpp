#include "Ticket.h"
#include "TextUtil.h"
#include <stdexcept>

Ticket::Ticket(const std::string& seatCode, const std::string& seatType, double price)
    : seatCode(seatCode), seatType(seatType), price(price) {
    if (price < 0) throw std::invalid_argument("Gia ve khong hop le");
}

std::string Ticket::getSeatCode() const { return seatCode; }
std::string Ticket::getSeatType() const { return seatType; }
double Ticket::getPrice() const { return price; }

std::string Ticket::toString() const {
    return seatCode + ":" + seatType + ":" + std::to_string(static_cast<long long>(price));
}

Ticket Ticket::fromString(const std::string& s) {
    auto p = text::split(s, ':');
    if (p.size() < 3) throw std::runtime_error("Du lieu ve bi loi: " + s);
    return Ticket(p[0], p[1], std::stod(p[2]));
}

std::ostream& operator<<(std::ostream& os, const Ticket& t) {
    return os << "Ghe " << t.seatCode << " (" << t.seatType << ") - " << t.price << "d";
}
