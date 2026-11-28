#include "crow_all.h"
#include "Seat.h"
#include <vector>
#include <memory>

int main() {
    crow::SimpleApp app;

    std::vector<std::unique_ptr<Seat>> seats;
    seats.push_back(std::make_unique<StandardSeat>("A1", 0, 0));
    seats.push_back(std::make_unique<VipSeat>("E5", 4, 4));
    seats.push_back(std::make_unique<CoupleSeat>("H1", 7, 0));

    // Trang chu
    CROW_ROUTE(app, "/")([] {
        return "<h1>He thong dat ve xem phim</h1>"
               "<a href='/api/seats'>Xem danh sach ghe</a>";
    });

    // API tra ve danh sach ghe dang JSON
    CROW_ROUTE(app, "/api/seats")([&seats] {
        crow::json::wvalue result;
        double basePrice = 80000;
        for (unsigned i = 0; i < seats.size(); ++i) {
            result[i]["code"]  = seats[i]->getCode();
            result[i]["type"]  = seats[i]->getType();
            result[i]["price"] = seats[i]->getPrice(basePrice);
        }
        return result;
    });

    app.port(8080).run();
}