#include "DateTime.h"
#include <sstream>
#include <iomanip>
#include <tuple>

static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}
static int daysInMonth(int m, int y) {
    static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && isLeap(y)) return 29;
    return days[m - 1];
}

DateTime::DateTime(int d, int m, int y, int h, int mi)
    : day(d), month(m), year(y), hour(h), minute(mi) {}

DateTime DateTime::fromString(const std::string& s) {
    int y, m, d, h, mi;
    char c1, c2, c3;   // cac dau '-', '-', ':'
    std::istringstream iss(s);
    iss >> y >> c1 >> m >> c2 >> d >> h >> c3 >> mi;
    return DateTime(d, m, y, h, mi);
}

std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << year << '-' << std::setfill('0')
        << std::setw(2) << month << '-' << std::setw(2) << day << ' '
        << std::setw(2) << hour << ':' << std::setw(2) << minute;
    return oss.str();
}

int DateTime::getHour() const { return hour; }
int DateTime::getMinute() const { return minute; }

// Cong them so phut (minutes >= 0), tu dong sang ngay/thang/nam moi
DateTime DateTime::operator+(int minutes) const {
    DateTime r = *this;
    int total = r.hour * 60 + r.minute + minutes;
    int addDays = total / (24 * 60);
    total %= 24 * 60;
    r.hour = total / 60;
    r.minute = total % 60;
    while (addDays-- > 0) {
        if (++r.day > daysInMonth(r.month, r.year)) {
            r.day = 1;
            if (++r.month > 12) { r.month = 1; ++r.year; }
        }
    }
    return r;
}

bool DateTime::operator<(const DateTime& o) const {
    return std::tie(year, month, day, hour, minute)
         < std::tie(o.year, o.month, o.day, o.hour, o.minute);
}

bool DateTime::operator==(const DateTime& o) const {
    return std::tie(year, month, day, hour, minute)
        == std::tie(o.year, o.month, o.day, o.hour, o.minute);
}

std::ostream& operator<<(std::ostream& os, const DateTime& dt) {
    return os << dt.toString();
}