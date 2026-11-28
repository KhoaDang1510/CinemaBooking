#include "Room.h"
#include "TextUtil.h"
#include <stdexcept>

Room::Room(const std::string& id, const std::string& name, int rows, int cols)
    : id(id), name(name), rows(rows), cols(cols) {
    text::check(id, "Ma phong");
    text::check(name, "Ten phong");
    if (rows < 2 || rows > 26 || cols < 2 || cols > 30)
        throw std::invalid_argument("Kich thuoc phong khong hop le");
    buildSeats();
}

// Quy tac so do: hang cuoi la ghe doi (moi ghe rong gap doi),
// 1/3 o giua la ghe VIP, con lai la ghe thuong.
void Room::buildSeats() {
    seats.clear();
    for (int r = 0; r < rows; ++r) {
        char letter = static_cast<char>('A' + r);
        std::string type;
        if (r == rows - 1)                          type = "Doi";
        else if (r >= rows / 3 && r < 2 * rows / 3) type = "VIP";
        else                                        type = "Thuong";

        int count = (type == "Doi") ? cols / 2 : cols;
        for (int c = 0; c < count; ++c) {
            std::string code = letter + std::to_string(c + 1);
            seats.push_back(Seat::create(type, code, r, c));
        }
    }
}

std::string Room::getId() const { return id; }
std::string Room::getName() const { return name; }
int Room::getRows() const { return rows; }
int Room::getCols() const { return cols; }
int Room::getSeatCount() const { return static_cast<int>(seats.size()); }

const std::vector<std::unique_ptr<Seat>>& Room::getSeats() const { return seats; }

const Seat* Room::findSeat(const std::string& code) const {
    for (const auto& s : seats)
        if (s->getCode() == code) return s.get();
    return nullptr;
}

std::string Room::toLine() const {
    return id + "|" + name + "|" + std::to_string(rows) + "|" + std::to_string(cols);
}

Room Room::fromLine(const std::string& line) {
    auto p = text::split(line, '|');
    if (p.size() < 4) throw std::runtime_error("Dong du lieu phong bi loi: " + line);
    return Room(p[0], p[1], std::stoi(p[2]), std::stoi(p[3]));
}
