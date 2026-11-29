#include "SeatStrategy.h"
#include <map>
#include <cmath>
#include <limits>
#include <stdexcept>

// So ghe tren 1 hang (hang ghe doi co so ghe bang 1/2)
static double rowWidth(const Seat& seat, const Room& room) {
    return static_cast<double>(room.getCols() / seat.getCapacity());
}

std::vector<std::string> SeatStrategy::recommend(const Showtime& st, double basePrice,
                                                 int people) const {
    if (people < 1 || people > 8) throw std::invalid_argument("So nguoi phai tu 1 den 8");
    const Room& room = *st.getRoom();

    // Gom ghe theo hang (map tu sap xep theo so hang)
    std::map<int, std::vector<const Seat*>> rows;
    for (const auto& s : room.getSeats()) rows[s->getRow()].push_back(s.get());

    double bestScore = -std::numeric_limits<double>::infinity();
    std::vector<std::string> best;

    for (auto& kv : rows) {
        std::vector<const Seat*>& seats = kv.second;   // da theo thu tu cot khi tao phong
        int capacity = seats.front()->getCapacity();    // ham ao: ghe doi = 2
        if (people == 1 && capacity > 1) continue;      // 1 nguoi khong can ghe doi
        int need = (people + capacity - 1) / capacity;  // so ghe can lay
        if (need > static_cast<int>(seats.size())) continue;

        // Truot "cua so" do dai need doc theo hang
        for (size_t i = 0; i + need <= seats.size(); ++i) {
            bool ok = true;
            double total = 0;
            for (int k = 0; k < need && ok; ++k) {
                const Seat* s = seats[i + k];
                if (st.isBooked(s->getCode())) ok = false;
                else if (k > 0 && s->getCol() != seats[i + k - 1]->getCol() + 1) ok = false;
                else total += scoreSeat(*s, room, basePrice);   // goi ham ao cua lop con
            }
            if (!ok) continue;
            double avg = total / need;
            if (avg > bestScore) {
                bestScore = avg;
                best.clear();
                for (int k = 0; k < need; ++k) best.push_back(seats[i + k]->getCode());
            }
        }
    }
    return best;
}

std::unique_ptr<SeatStrategy> SeatStrategy::create(const std::string& code) {
    if (code == "BEST")     return std::make_unique<BestViewStrategy>();
    if (code == "CHEAPEST") return std::make_unique<CheapestStrategy>();
    if (code == "EXIT")     return std::make_unique<NearExitStrategy>();
    throw std::invalid_argument("Tieu chi chon ghe khong hop le");
}

// ---------------- Xem dep nhat ----------------
std::string BestViewStrategy::getCode() const { return "BEST"; }
std::string BestViewStrategy::getName() const { return "Xem đẹp nhất"; }
std::string BestViewStrategy::getNote() const { return "Giữa màn hình, khoảng 2/3 phòng"; }
double BestViewStrategy::scoreSeat(const Seat& seat, const Room& room, double) const {
    double rows = room.getRows();
    double width = rowWidth(seat, room);
    double idealRow = (rows - 1) * 0.65;
    double center = (width - 1) / 2.0;
    double dr = std::abs(seat.getRow() - idealRow) / rows;
    double dc = std::abs(seat.getCol() - center) / width;
    return -(dr * 1.0 + dc * 1.2);
}

// ---------------- Re nhat ----------------
std::string CheapestStrategy::getCode() const { return "CHEAPEST"; }
std::string CheapestStrategy::getName() const { return "Rẻ nhất"; }
std::string CheapestStrategy::getNote() const { return "Giá mỗi người thấp nhất"; }
double CheapestStrategy::scoreSeat(const Seat& seat, const Room& room, double basePrice) const {
    double perPerson = seat.getPrice(basePrice) / seat.getCapacity();   // da hinh 2 lan
    double width = rowWidth(seat, room);
    double dc = std::abs(seat.getCol() - (width - 1) / 2.0) / width;
    return -perPerson - dc * 100;   // cung gia thi uu tien gan giua
}

// ---------------- Gan loi ra ----------------
std::string NearExitStrategy::getCode() const { return "EXIT"; }
std::string NearExitStrategy::getName() const { return "Gần lối ra"; }
std::string NearExitStrategy::getNote() const { return "Lối ra ở hai bên cuối phòng"; }
double NearExitStrategy::scoreSeat(const Seat& seat, const Room& room, double) const {
    double rows = room.getRows();
    double width = rowWidth(seat, room);
    double toSide = std::min<double>(seat.getCol(), width - 1 - seat.getCol()) / width;
    double toBack = (rows - 1 - seat.getRow()) / rows;
    return -(toSide * 1.0 + toBack * 0.6);
}
