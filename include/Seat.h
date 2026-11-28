#pragma once
#include <string>
#include <iostream>

// Lop truu tuong: khong the tao doi tuong Seat truc tiep
class Seat {
protected:
    std::string code;   // Ma ghe, VD: "A5"
    int row, col;
public:
    Seat(const std::string& code, int row, int col);
    virtual ~Seat() = default;

    std::string getCode() const;
    int getRow() const;
    int getCol() const;

    // Ham thuan ao -> lop con bat buoc phai ghi de
    virtual double getPrice(double basePrice) const = 0;
    virtual std::string getType() const = 0;

    // Qua tai toan tu << de in ghe
    friend std::ostream& operator<<(std::ostream& os, const Seat& s);
};

class StandardSeat : public Seat {
public:
    using Seat::Seat;   // dung lai constructor cua Seat
    double getPrice(double basePrice) const override;
    std::string getType() const override;
};

class VipSeat : public Seat {
public:
    using Seat::Seat;
    double getPrice(double basePrice) const override;
    std::string getType() const override;
};

class CoupleSeat : public Seat {
public:
    using Seat::Seat;
    double getPrice(double basePrice) const override;
    std::string getType() const override;
};