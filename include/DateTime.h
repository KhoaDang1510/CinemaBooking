#pragma once
#include <string>
#include <iostream>

class DateTime {
private:
    int day, month, year, hour, minute;
public:
    DateTime(int d = 1, int m = 1, int y = 2026, int h = 0, int mi = 0);

    // Doc tu chuoi "2026-12-05 19:30"
    static DateTime fromString(const std::string& s);
    std::string toString() const;

    int getHour() const;
    int getMinute() const;

    // Qua tai toan tu
    DateTime operator+(int minutes) const;          // cong them so phut
    bool operator<(const DateTime& other) const;    // so sanh truoc/sau
    bool operator==(const DateTime& other) const;
    friend std::ostream& operator<<(std::ostream& os, const DateTime& dt);
};