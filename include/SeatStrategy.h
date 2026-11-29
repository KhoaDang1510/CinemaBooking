#pragma once
#include "Showtime.h"
#include <string>
#include <vector>
#include <memory>

// ============================================================
// CHUC NANG SANG TAO 1: "Chon ghe giup toi"
// Lop truu tuong SeatStrategy: moi chien luoc cham diem ghe theo
// cach rieng (da hinh). Thuat toan tim cum ghe lien nhau (recommend)
// viet 1 lan o lop cha va dung chung cho moi chien luoc.
// ============================================================
class SeatStrategy {
public:
    virtual ~SeatStrategy() = default;

    virtual std::string getCode() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getNote() const = 0;

    // Diem cua 1 ghe: cang cao cang tot
    virtual double scoreSeat(const Seat& seat, const Room& room, double basePrice) const = 0;

    // Tim cum ghe lien nhau, cung hang, con trong, du cho "people" nguoi,
    // co diem trung binh cao nhat. Tra ve danh sach ma ghe (rong neu khong tim duoc).
    std::vector<std::string> recommend(const Showtime& st, double basePrice, int people) const;

    static std::unique_ptr<SeatStrategy> create(const std::string& code);
};

// Xem dep nhat: gan giua man hinh, hang khoang 2/3 phong
class BestViewStrategy : public SeatStrategy {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double scoreSeat(const Seat& seat, const Room& room, double basePrice) const override;
};

// Re nhat: gia moi nguoi thap nhat
class CheapestStrategy : public SeatStrategy {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double scoreSeat(const Seat& seat, const Room& room, double basePrice) const override;
};

// Gan loi ra: loi ra o 2 ben cuoi phong
class NearExitStrategy : public SeatStrategy {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double scoreSeat(const Seat& seat, const Room& room, double basePrice) const override;
};
