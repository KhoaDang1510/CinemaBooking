#include "crow_all.h"
#include "Seat.h"
#include "DateTime.h"
#include "Movie.h"
#include <vector>
#include <memory>

int main() {
    // ===== Du lieu thu =====
    std::vector<std::unique_ptr<Seat>> seats;
    seats.push_back(std::make_unique<StandardSeat>("A1", 0, 0));
    seats.push_back(std::make_unique<VipSeat>("E5", 4, 4));
    seats.push_back(std::make_unique<CoupleSeat>("H1", 7, 0));

    std::vector<Movie> movies = {
        Movie("M01", "Dune: Part Two", "Vien tuong", 166),
        Movie("M02", "Inside Out 2", "Hoat hinh", 96)
    };

    // ===== Test DateTime trong console =====
    DateTime start = DateTime::fromString("2026-12-05 22:30");
    DateTime end = start + movies[0].getDuration();
    std::cout << "Phim: " << movies[0] << "\n";
    std::cout << "Bat dau: " << start << " -> Ket thuc: " << end << "\n";

    // ===== Web =====
    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([] {
        return "<h1>He thong dat ve xem phim</h1>"
               "<a href='/api/seats'>Xem ghe</a> | "
               "<a href='/api/movies'>Xem phim</a>";
    });

    CROW_ROUTE(app, "/api/seats")([&seats] {
        crow::json::wvalue result;
        for (unsigned i = 0; i < seats.size(); ++i) {
            result[i]["code"]  = seats[i]->getCode();
            result[i]["type"]  = seats[i]->getType();
            result[i]["price"] = seats[i]->getPrice(80000);
        }
        return result;
    });

    CROW_ROUTE(app, "/api/movies")([&movies] {
        crow::json::wvalue result;
        for (unsigned i = 0; i < movies.size(); ++i) {
            result[i]["id"]       = movies[i].getId();
            result[i]["title"]    = movies[i].getTitle();
            result[i]["genre"]    = movies[i].getGenre();
            result[i]["duration"] = movies[i].getDuration();
        }
        return result;
    });

    app.port(8080).run();
}