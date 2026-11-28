#pragma once
#include <string>
#include <memory>

// ============================================================
// Lop truu tuong Payment: moi phuong thuc thanh toan co
// cach tinh phi/giam gia rieng -> DA HINH qua ham ao.
// ============================================================
class Payment {
public:
    virtual ~Payment() = default;

    virtual std::string getCode() const = 0;   // "CASH", "CARD", "MOMO" (luu vao file)
    virtual std::string getName() const = 0;   // ten hien thi
    virtual std::string getNote() const = 0;   // mo ta uu dai / phi
    // So tien dieu chinh: duong = phu phi, am = giam gia
    virtual double adjustment(double amount) const = 0;

    // Ham thuong (khong ao) dung chung, ben trong goi ham ao adjustment()
    double finalAmount(double amount) const;

    static std::unique_ptr<Payment> create(const std::string& code);
};

class CashPayment : public Payment {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double adjustment(double amount) const override;
};

class CardPayment : public Payment {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double adjustment(double amount) const override;
};

class MomoPayment : public Payment {
public:
    std::string getCode() const override;
    std::string getName() const override;
    std::string getNote() const override;
    double adjustment(double amount) const override;
};
