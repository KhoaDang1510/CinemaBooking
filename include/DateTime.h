#pragma once
#include <string>
#include <iostream>

// ============================================================
// Lop DateTime: luu ngay gio, the hien QUA TAI TOAN TU (+, <, ==, <<)
// ============================================================
class DateTime {
private:
    int day, month, year, hour, minute;
public:
    DateTime(int d = 1, int m = 1, int y = 2026, int h = 0, int mi = 0);

    // Doc tu chuoi "2026-12-05 19:30" hoac "2026-12-05T19:30" (tu o nhap tren web)
    static DateTime fromString(const std::string& s);
    static DateTime now();   // thoi diem hien tai cua may
    std::string toString() const;

    int getDay() const;
    int getMonth() const;
    int getYear() const;
    int getHour() const;
    int getMinute() const;

    // Qua tai toan tu
    DateTime operator+(int minutes) const;          // cong them so phut
    bool operator<(const DateTime& other) const;    // so sanh truoc/sau
    bool operator==(const DateTime& other) const;
    friend std::ostream& operator<<(std::ostream& os, const DateTime& dt);
};
