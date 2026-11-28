#include "Booking.h"
#include "TextUtil.h"
#include <stdexcept>

Booking::Booking(const std::string& id, const std::string& customerId,
                 const std::string& showtimeId, const DateTime& createdAt,
                 const std::string& paymentCode)
    : id(id), customerId(customerId), showtimeId(showtimeId),
      createdAt(createdAt), status("PAID"), paymentCode(paymentCode) {}

Booking& Booking::operator+=(const Ticket& t) {
    tickets.push_back(t);
    return *this;
}

std::string Booking::getId() const { return id; }
std::string Booking::getCustomerId() const { return customerId; }
std::string Booking::getShowtimeId() const { return showtimeId; }
DateTime Booking::getCreatedAt() const { return createdAt; }
std::string Booking::getStatus() const { return status; }
std::string Booking::getPaymentCode() const { return paymentCode; }
const std::vector<Ticket>& Booking::getTickets() const { return tickets; }
double Booking::getTotal() const { return total; }
bool Booking::isActive() const { return status == "PAID"; }

double Booking::getSubtotal() const {
    double sum = 0;
    for (const auto& t : tickets) sum += t.getPrice();
    return sum;
}

void Booking::setTotal(double t) {
    if (t < 0) throw std::invalid_argument("Tong tien khong hop le");
    total = t;
}

void Booking::cancel() {
    if (!isActive()) throw std::runtime_error("Don nay da bi huy truoc do");
    status = "CANCELLED";
}

std::string Booking::toLine() const {
    std::string seats;
    for (size_t i = 0; i < tickets.size(); ++i) {
        if (i > 0) seats += ",";
        seats += tickets[i].toString();
    }
    return id + "|" + customerId + "|" + showtimeId + "|" + createdAt.toString() + "|" +
           status + "|" + paymentCode + "|" +
           std::to_string(static_cast<long long>(total)) + "|" + seats;
}

Booking Booking::fromLine(const std::string& line) {
    auto p = text::split(line, '|');
    if (p.size() < 8) throw std::runtime_error("Dong du lieu don ve bi loi: " + line);
    Booking b(p[0], p[1], p[2], DateTime::fromString(p[3]), p[5]);
    b.status = p[4];
    b.total = std::stod(p[6]);
    for (const auto& t : text::split(p[7], ','))
        if (!t.empty()) b += Ticket::fromString(t);
    return b;
}
