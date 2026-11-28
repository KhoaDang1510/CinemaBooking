#pragma once
#include <string>
#include <memory>

// ============================================================
// Lop truu tuong Person: phan chung cua moi nguoi dung.
// Customer va Admin KE THUA Person va ghi de cac ham ao.
// ============================================================
class Person {
protected:
    std::string id, username, passwordHash, fullName;

    std::string baseLine() const;   // phan dong file chung cho moi loai nguoi dung
public:
    Person(const std::string& id, const std::string& username,
           const std::string& passwordHash, const std::string& fullName);
    virtual ~Person() = default;

    std::string getId() const;
    std::string getUsername() const;
    std::string getFullName() const;
    bool checkPassword(const std::string& password) const;

    static std::string hashPassword(const std::string& password);

    // Ham thuan ao: moi loai nguoi dung tu dinh nghia
    virtual std::string getRole() const = 0;
    virtual bool canManageSystem() const = 0;
    virtual std::string toLine() const = 0;

    // Tao dung lop con tu 1 dong file (dua vao cot vai tro)
    static std::unique_ptr<Person> fromLine(const std::string& line);
};

class Customer : public Person {
private:
    int points = 0;   // diem tich luy: 1 diem / 10.000d
public:
    Customer(const std::string& id, const std::string& username,
             const std::string& passwordHash, const std::string& fullName, int points = 0);

    int getPoints() const;
    void addPoints(int p);
    void removePoints(int p);
    std::string getRank() const;   // hang thanh vien theo diem

    std::string getRole() const override;
    bool canManageSystem() const override;
    std::string toLine() const override;
};

class Admin : public Person {
public:
    using Person::Person;
    std::string getRole() const override;
    bool canManageSystem() const override;
    std::string toLine() const override;
};
