#include "Person.h"
#include "TextUtil.h"
#include <functional>
#include <stdexcept>
#include <algorithm>

// ----------------------- Person -----------------------
Person::Person(const std::string& id, const std::string& username,
               const std::string& passwordHash, const std::string& fullName)
    : id(id), username(username), passwordHash(passwordHash), fullName(fullName) {
    text::check(username, "Ten dang nhap");
    text::check(fullName, "Ho ten");
}

std::string Person::getId() const { return id; }
std::string Person::getUsername() const { return username; }
std::string Person::getFullName() const { return fullName; }

bool Person::checkPassword(const std::string& password) const {
    return hashPassword(password) == passwordHash;
}

// Luu y: std::hash chi dung cho muc dich hoc tap, khong an toan nhu bcrypt
std::string Person::hashPassword(const std::string& password) {
    return std::to_string(std::hash<std::string>{}("cinema_salt_" + password));
}

std::string Person::baseLine() const {
    return id + "|" + username + "|" + passwordHash + "|" + fullName;
}

std::unique_ptr<Person> Person::fromLine(const std::string& line) {
    auto p = text::split(line, '|');
    if (p.size() < 5) throw std::runtime_error("Dong du lieu nguoi dung bi loi: " + line);
    if (p[4] == "ADMIN") return std::make_unique<Admin>(p[0], p[1], p[2], p[3]);
    int points = p.size() > 5 && !p[5].empty() ? std::stoi(p[5]) : 0;
    return std::make_unique<Customer>(p[0], p[1], p[2], p[3], points);
}

// ----------------------- Customer -----------------------
Customer::Customer(const std::string& id, const std::string& username,
                   const std::string& passwordHash, const std::string& fullName, int points)
    : Person(id, username, passwordHash, fullName), points(points) {}

int Customer::getPoints() const { return points; }
void Customer::addPoints(int p) { if (p > 0) points += p; }
void Customer::removePoints(int p) { points = std::max(0, points - p); }

std::string Customer::getRank() const {
    if (points >= 200) return "Vang";
    if (points >= 50)  return "Bac";
    return "Thanh vien";
}

std::string Customer::getRole() const { return "CUSTOMER"; }
bool Customer::canManageSystem() const { return false; }
std::string Customer::toLine() const {
    return baseLine() + "|CUSTOMER|" + std::to_string(points);
}

// ----------------------- Admin -----------------------
std::string Admin::getRole() const { return "ADMIN"; }
bool Admin::canManageSystem() const { return true; }
std::string Admin::toLine() const { return baseLine() + "|ADMIN|0"; }
