#include "PricingRule.h"

// ---------------- Suat sang ----------------
std::string MorningRule::getName() const { return "Suất sáng -20%"; }
bool MorningRule::appliesTo(const Showtime& st) const { return st.getStart().getHour() < 12; }
double MorningRule::apply(double price) const { return price * 0.8; }

// ---------------- Thu Tu vui ve ----------------
std::string WednesdayRule::getName() const { return "Thứ Tư vui vẻ -15%"; }
bool WednesdayRule::appliesTo(const Showtime& st) const { return st.getStart().getWeekday() == 3; }
double WednesdayRule::apply(double price) const { return price * 0.85; }

// ---------------- Cuoi tuan ----------------
std::string WeekendRule::getName() const { return "Cuối tuần +10%"; }
bool WeekendRule::appliesTo(const Showtime& st) const {
    int wd = st.getStart().getWeekday();
    return wd == 0 || wd == 6;
}
double WeekendRule::apply(double price) const { return price * 1.1; }

// ---------------- Sap het ghe ----------------
std::string AlmostFullRule::getName() const { return "Sắp hết ghế +15%"; }
bool AlmostFullRule::appliesTo(const Showtime& st) const {
    int total = st.getRoom()->getSeatCount();
    return st.getAvailableCount() * 5 < total;   // con duoi 20%
}
double AlmostFullRule::apply(double price) const { return price * 1.15; }
