#pragma once
#include "Showtime.h"
#include <string>

// ============================================================
// CHUC NANG SANG TAO 3: Gia ve linh hoat
// Lop truu tuong PricingRule: moi luat tu quyet dinh
//  - co ap dung cho suat chieu nay khong (appliesTo)
//  - gia thay doi the nao (apply)
// CinemaSystem giu vector<unique_ptr<PricingRule>> va ap lan luot.
// ============================================================
class PricingRule {
public:
    virtual ~PricingRule() = default;
    virtual std::string getName() const = 0;
    virtual bool appliesTo(const Showtime& st) const = 0;
    virtual double apply(double price) const = 0;
};

// Suat chieu truoc 12h: giam 20%
class MorningRule : public PricingRule {
public:
    std::string getName() const override;
    bool appliesTo(const Showtime& st) const override;
    double apply(double price) const override;
};

// Thu Tu vui ve: giam 15%
class WednesdayRule : public PricingRule {
public:
    std::string getName() const override;
    bool appliesTo(const Showtime& st) const override;
    double apply(double price) const override;
};

// Thu 7, Chu nhat: tang 10%
class WeekendRule : public PricingRule {
public:
    std::string getName() const override;
    bool appliesTo(const Showtime& st) const override;
    double apply(double price) const override;
};

// Con duoi 20% ghe trong: tang 15%
class AlmostFullRule : public PricingRule {
public:
    std::string getName() const override;
    bool appliesTo(const Showtime& st) const override;
    double apply(double price) const override;
};
