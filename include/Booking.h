#pragma once
#include "Ticket.h"
#include "DateTime.h"
#include <string>
#include <vector>

// ============================================================
// Lop Booking (don dat ve): HOP THANH tu nhieu Ticket.
// Qua tai toan tu += de them ve vao don.
// ============================================================
class Booking {
private:
    std::string id, customerId, showtimeId;
    DateTime createdAt;
    std::string status;        // "PAID" hoac "CANCELLED"
    std::string paymentCode;   // "CASH", "CARD", "MOMO"
    double total = 0;          // so tien thuc tra (sau phi/giam gia)
    std::vector<Ticket> tickets;
public:
    Booking(const std::string& id, const std::string& customerId,
            const std::string& showtimeId, const DateTime& createdAt,
            const std::string& paymentCode);

    Booking& operator+=(const Ticket& t);   // them 1 ve vao don

    std::string getId() const;
    std::string getCustomerId() const;
    std::string getShowtimeId() const;
    DateTime getCreatedAt() const;
    std::string getStatus() const;
    std::string getPaymentCode() const;
    const std::vector<Ticket>& getTickets() const;
    double getSubtotal() const;   // tong gia ve truoc phi/giam gia
    double getTotal() const;
    bool isActive() const;

    void setTotal(double t);
    void cancel();

    // "B0001|U0002|ST01|2026-11-28 15:00|PAID|MOMO|190000|A5:VIP:104000,A6:VIP:104000"
    std::string toLine() const;
    static Booking fromLine(const std::string& line);
};

