#include "DateTime.h"
#include <sstream>
#include <iomanip>
#include <tuple>
#include <ctime>
#include <stdexcept>

static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}
static int daysInMonth(int m, int y) {
    static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && isLeap(y)) return 29;
    return days[m - 1];
}

// So ngay tu 01/01/1970 (thuat toan "days from civil" cua Howard Hinnant)
static long long daysFromCivil(int y, int m, int d) {
    y -= m <= 2;
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const long long yoe = y - era * 400;
    const long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

DateTime::DateTime(int d, int m, int y, int h, int mi)
    : day(d), month(m), year(y), hour(h), minute(mi) {
    if (m < 1 || m > 12 || d < 1 || d > daysInMonth(m, y) ||
        h < 0 || h > 23 || mi < 0 || mi > 59)
        throw std::invalid_argument("Ngay gio khong hop le");
}

DateTime DateTime::fromString(const std::string& input) {
    std::string s = input;
    for (char& c : s) if (c == 'T') c = ' ';   // "2026-12-05T19:30" -> "2026-12-05 19:30"
    int y, m, d, h, mi;
    char c1, c2, c3;   // cac dau '-', '-', ':'
    std::istringstream iss(s);
    if (!(iss >> y >> c1 >> m >> c2 >> d >> h >> c3 >> mi) ||
        c1 != '-' || c2 != '-' || c3 != ':')
        throw std::invalid_argument("Sai dinh dang ngay gio: " + input);
    return DateTime(d, m, y, h, mi);
}

DateTime DateTime::now() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    return DateTime(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900,
                    lt->tm_hour, lt->tm_min);
}

std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << year << '-' << std::setfill('0')
        << std::setw(2) << month << '-' << std::setw(2) << day << ' '
        << std::setw(2) << hour << ':' << std::setw(2) << minute;
    return oss.str();
}

int DateTime::getDay() const { return day; }
int DateTime::getMonth() const { return month; }
int DateTime::getYear() const { return year; }
int DateTime::getHour() const { return hour; }
int DateTime::getMinute() const { return minute; }

long long DateTime::toMinutes() const {
    return daysFromCivil(year, month, day) * 24 * 60 + hour * 60 + minute;
}

int DateTime::getWeekday() const {
    long long days = daysFromCivil(year, month, day);   // 01/01/1970 la Thu 5
    return static_cast<int>(((days % 7) + 7 + 4) % 7);
}

std::string DateTime::dateString() const {
    return toString().substr(0, 10);
}

int DateTime::operator-(const DateTime& other) const {
    return static_cast<int>(toMinutes() - other.toMinutes());
}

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
