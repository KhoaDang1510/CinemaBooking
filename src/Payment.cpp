#include "Payment.h"
#include <stdexcept>
#include <algorithm>

double Payment::finalAmount(double amount) const {
    return amount + adjustment(amount);   // lien ket dong: goi adjustment() cua lop con
}

std::unique_ptr<Payment> Payment::create(const std::string& code) {
    if (code == "CASH") return std::make_unique<CashPayment>();
    if (code == "CARD") return std::make_unique<CardPayment>();
    if (code == "MOMO") return std::make_unique<MomoPayment>();
    throw std::invalid_argument("Phuong thuc thanh toan khong hop le");
}

// Tien mat: khong phi
std::string CashPayment::getCode() const { return "CASH"; }
std::string CashPayment::getName() const { return "Tiền mặt tại quầy"; }
std::string CashPayment::getNote() const { return "Không mất phí"; }
double CashPayment::adjustment(double) const { return 0; }

// The ngan hang: phi 1%
std::string CardPayment::getCode() const { return "CARD"; }
std::string CardPayment::getName() const { return "Thẻ ngân hàng"; }
std::string CardPayment::getNote() const { return "Phí xử lý 1%"; }
double CardPayment::adjustment(double amount) const { return amount * 0.01; }

// Vi MoMo: giam 5%, toi da 20.000d
std::string MomoPayment::getCode() const { return "MOMO"; }
std::string MomoPayment::getName() const { return "Ví MoMo"; }
std::string MomoPayment::getNote() const { return "Giảm 5% (tối đa 20.000đ)"; }
double MomoPayment::adjustment(double amount) const {
    return -std::min(amount * 0.05, 20000.0);
}
