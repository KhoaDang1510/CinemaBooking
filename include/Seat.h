#pragma once
#include <string>
#include <iostream>
#include <memory>

// ============================================================
// Lop truu tuong Seat: khong the tao doi tuong "ghe chung chung".
// Moi loai ghe cu the (thuong, VIP, doi) tu dinh nghia cach tinh gia.
// ============================================================
class Seat {
protected:
    std::string code;   // Ma ghe, VD: "A5"
    int row, col;       // Vi tri trong phong (tinh tu 0)
public:
    Seat(const std::string& code, int row, int col);
    virtual ~Seat() = default;   // virtual de xoa dung lop con qua con tro lop cha

    std::string getCode() const;
    int getRow() const;
    int getCol() const;

    // Ham thuan ao -> lop con BAT BUOC ghi de (da hinh)
    virtual double getPrice(double basePrice) const = 0;
    virtual std::string getType() const = 0;
    // So nguoi ngoi duoc (ham ao co san cai dat mac dinh = 1, ghe doi ghi de = 2)
    virtual int getCapacity() const;

    // Tao ghe theo ten loai (dung khi dung phong chieu)
    static std::unique_ptr<Seat> create(const std::string& type,
                                        const std::string& code, int row, int col);

    // Qua tai toan tu
    bool operator==(const Seat& other) const;   // 2 ghe trung ma
    friend std::ostream& operator<<(std::ostream& os, const Seat& s);
};

class StandardSeat : public Seat {
public:
    using Seat::Seat;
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
    int getCapacity() const override;
};
