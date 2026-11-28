#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>

// Cac ham tien ich dung chung khi doc/ghi file (khong phai lop)
namespace text {

// Tach 1 dong theo ky tu phan cach, VD "M01|Dune|166" -> {"M01","Dune","166"}
inline std::vector<std::string> split(const std::string& line, char delim) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delim)) parts.push_back(item);
    if (!line.empty() && line.back() == delim) parts.push_back("");
    return parts;
}

// Khong cho phep ky tu '|' va xuong dong vi se lam hong file du lieu
inline void check(const std::string& value, const std::string& field, bool allowEmpty = false) {
    if (!allowEmpty && value.empty())
        throw std::invalid_argument(field + " khong duoc de trong");
    if (value.find_first_of("|\r\n") != std::string::npos)
        throw std::invalid_argument(field + " khong duoc chua ky tu '|' hoac xuong dong");
}

} // namespace text
