#include "WebServer.h"
#include "crow_all.h"
#include "TextUtil.h"
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>

namespace {

using json = crow::json::wvalue;

// ------------------------------------------------------------
// Ham tro giup tao phan hoi
// ------------------------------------------------------------
crow::response sendJson(int code, json&& body) {
    crow::response res(code, body.dump());
    res.set_header("Content-Type", "application/json; charset=utf-8");
    return res;
}

crow::response ok(json&& body) { return sendJson(200, std::move(body)); }

crow::response okMessage(const std::string& msg) {
    json j;
    j["message"] = msg;
    return sendJson(200, std::move(j));
}

crow::response error(int code, const std::string& msg) {
    json j;
    j["error"] = msg;
    return sendJson(code, std::move(j));
}

crow::response sendFile(const std::string& path, const std::string& type) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return crow::response(404, "Khong tim thay file: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    crow::response res(200, ss.str());
    res.set_header("Content-Type", type);
    return res;
}

// Bat moi loi nem ra tu CinemaSystem va tra ve thong bao cho trinh duyet
template <typename F>
crow::response guard(F&& handler) {
    try {
        return handler();
    } catch (const std::exception& e) {
        return error(400, e.what());
    }
}

// Lay token dang nhap tu header "Authorization: Bearer <token>"
std::string tokenOf(const crow::request& req) {
    std::string h = req.get_header_value("Authorization");
    const std::string prefix = "Bearer ";
    if (h.rfind(prefix, 0) == 0) return h.substr(prefix.size());
    return h;
}

// ------------------------------------------------------------
// Doc du lieu JSON gui len
// ------------------------------------------------------------
std::string getStr(const crow::json::rvalue& body, const char* key) {
    if (!body.has(key) || body[key].t() != crow::json::type::String) return "";
    return std::string(body[key].s());
}

double getNum(const crow::json::rvalue& body, const char* key) {
    if (!body.has(key) || body[key].t() != crow::json::type::Number) return 0;
    return body[key].d();
}

// ------------------------------------------------------------
// Chuyen doi tuong C++ -> JSON
// ------------------------------------------------------------
json toJson(const Movie& m) {
    json j;
    j["id"] = m.getId();
    j["title"] = m.getTitle();
    j["genre"] = m.getGenre();
    j["duration"] = m.getDuration();
    j["description"] = m.getDescription();
    j["poster"] = m.getPoster();
    return j;
}

json toJson(const ShowtimeView& s) {
    json j;
    j["id"] = s.id;
    j["movieId"] = s.movieId;
    j["movieTitle"] = s.movieTitle;
    j["roomId"] = s.roomId;
    j["roomName"] = s.roomName;
    j["start"] = s.start;
    j["end"] = s.end;
    j["basePrice"] = s.basePrice;
    j["finalPrice"] = s.finalPrice;
    json::list rules;
    for (const auto& r : s.rules) {
        json item;
        item = r;
        rules.push_back(std::move(item));
    }
    j["rules"] = json(std::move(rules));
    j["available"] = s.available;
    j["total"] = s.total;
    j["upcoming"] = s.upcoming;
    return j;
}

json toJson(const SeatView& s) {
    json j;
    j["code"] = s.code;
    j["type"] = s.type;
    j["row"] = s.row;
    j["col"] = s.col;
    j["price"] = s.price;
    j["booked"] = s.booked;
    return j;
}

json toJson(const UserView& u) {
    json j;
    j["id"] = u.id;
    j["username"] = u.username;
    j["fullName"] = u.fullName;
    j["role"] = u.role;
    j["rank"] = u.rank;
    j["points"] = u.points;
    return j;
}

json toJson(const RoomView& r) {
    json j;
    j["id"] = r.id;
    j["name"] = r.name;
    j["rows"] = r.rows;
    j["cols"] = r.cols;
    j["seatCount"] = r.seatCount;
    return j;
}

json toJson(const PaymentView& p) {
    json j;
    j["code"] = p.code;
    j["name"] = p.name;
    j["note"] = p.note;
    return j;
}

json toJson(const BookingView& v) {
    const Booking& b = v.booking;
    json j;
    j["id"] = b.getId();
    j["status"] = b.getStatus();
    j["createdAt"] = b.getCreatedAt().toString();
    j["showtimeId"] = b.getShowtimeId();
    j["movieTitle"] = v.movieTitle;
    j["roomName"] = v.roomName;
    j["start"] = v.start;
    j["customerName"] = v.customerName;
    j["paymentName"] = v.paymentName;
    j["subtotal"] = b.getSubtotal();
    j["total"] = b.getTotal();
    json::list tickets;
    for (const auto& t : b.getTickets()) {
        json tj;
        tj["seat"] = t.getSeatCode();
        tj["type"] = t.getSeatType();
        tj["price"] = t.getPrice();
        tickets.push_back(std::move(tj));
    }
    j["tickets"] = json(std::move(tickets));
    return j;
}

json toJson(const Stats& s) {
    json j;
    j["revenue"] = s.revenue;
    j["ticketsSold"] = s.ticketsSold;
    j["activeBookings"] = s.activeBookings;
    j["cancelledBookings"] = s.cancelledBookings;
    j["movieCount"] = s.movieCount;
    j["showtimeCount"] = s.showtimeCount;
    j["customerCount"] = s.customerCount;
    json::list byMovie;
    for (const auto& kv : s.revenueByMovie) {
        json m;
        m["title"] = kv.first;
        m["revenue"] = kv.second;
        byMovie.push_back(std::move(m));
    }
    j["revenueByMovie"] = json(std::move(byMovie));
    return j;
}

json toJson(const MarathonPlanView& p) {
    json j;
    json::list shows, gaps;
    for (const auto& s : p.shows) shows.push_back(toJson(s));
    for (int g : p.gaps) {
        json item;
        item = g;
        gaps.push_back(std::move(item));
    }
    j["shows"] = json(std::move(shows));
    j["gaps"] = json(std::move(gaps));
    j["totalGap"] = p.totalGap;
    return j;
}

json toJson(const std::string& s) {
    json j;
    j = s;
    return j;
}

// Lay tham so so nguyen tren URL, VD ?count=3
int intParam(const crow::request& req, const char* key, int fallback) {
    const char* v = req.url_params.get(key);
    return v ? std::atoi(v) : fallback;
}

// Danh sach bat ky -> JSON array
template <typename T>
json toJsonList(const std::vector<T>& items) {
    json::list list;
    for (const auto& item : items) list.push_back(toJson(item));
    return json(std::move(list));
}

} // namespace

// ============================================================
WebServer::WebServer(CinemaSystem& cinema, const std::string& webDir)
    : cinema(cinema), webDir(webDir) {}

void WebServer::run(int port) {
    crow::SimpleApp app;
    app.loglevel(crow::LogLevel::Warning);

    // ---------------- Giao dien (file tinh) ----------------
    CROW_ROUTE(app, "/")([this] {
        return sendFile(webDir + "/index.html", "text/html; charset=utf-8");
    });
    CROW_ROUTE(app, "/style.css")([this] {
        return sendFile(webDir + "/style.css", "text/css; charset=utf-8");
    });
    CROW_ROUTE(app, "/app.js")([this] {
        return sendFile(webDir + "/app.js", "application/javascript; charset=utf-8");
    });

    // Anh poster: web/posters/<ten file>
    CROW_ROUTE(app, "/posters/<string>")([this](std::string name) {
        if (name.find("..") != std::string::npos || name.find_first_of("/\\") != std::string::npos)
            return crow::response(400, "Ten file khong hop le");
        std::string ext = name.substr(name.find_last_of('.') + 1);
        for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        std::string type = ext == "png" ? "image/png" : ext == "webp" ? "image/webp" : "image/jpeg";
        return sendFile(webDir + "/posters/" + name, type);
    });

    // ---------------- Tai khoan ----------------
    CROW_ROUTE(app, "/api/login").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        return guard([&] {
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            std::string token = cinema.login(getStr(body, "username"), getStr(body, "password"));
            json res;
            res["token"] = token;
            res["user"] = toJson(*cinema.getUser(token));
            return ok(std::move(res));
        });
    });

    CROW_ROUTE(app, "/api/register").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        return guard([&] {
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            std::string username = getStr(body, "username");
            std::string password = getStr(body, "password");
            cinema.registerCustomer(username, password, getStr(body, "fullName"));
            std::string token = cinema.login(username, password);   // dang ky xong tu dang nhap
            json res;
            res["token"] = token;
            res["user"] = toJson(*cinema.getUser(token));
            return ok(std::move(res));
        });
    });

    CROW_ROUTE(app, "/api/logout").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        cinema.logout(tokenOf(req));
        return okMessage("Da dang xuat");
    });

    CROW_ROUTE(app, "/api/me")([this](const crow::request& req) {
        auto user = cinema.getUser(tokenOf(req));
        if (!user) return error(401, "Chua dang nhap");
        return ok(toJson(*user));
    });

    // ---------------- Thong tin cong khai ----------------
    // /api/movies?genre=Hoat%20hinh&mood=vui -> loc theo the loai va/hoac tam trang
    CROW_ROUTE(app, "/api/movies")([this](const crow::request& req) {
        return guard([&] {
            const char* genre = req.url_params.get("genre");
            const char* mood = req.url_params.get("mood");
            return ok(toJsonList(cinema.getMovies(genre ? genre : "", mood ? mood : "")));
        });
    });

    // ---------------- Chuc nang sang tao ----------------
    CROW_ROUTE(app, "/api/moods")([this] {
        return ok(toJsonList(cinema.getMoods()));
    });

    CROW_ROUTE(app, "/api/strategies")([this] {
        return ok(toJsonList(cinema.getSeatStrategies()));
    });

    // /api/showtimes/ST001/recommend?count=3&strategy=BEST
    CROW_ROUTE(app, "/api/showtimes/<string>/recommend")
    ([this](const crow::request& req, std::string id) {
        return guard([&] {
            const char* strategy = req.url_params.get("strategy");
            auto seats = cinema.recommendSeats(id, intParam(req, "count", 2),
                                               strategy ? strategy : "BEST");
            return ok(toJsonList(seats));
        });
    });

    // /api/marathon?movies=M001,M002&date=2026-11-30&people=2&maxGap=90
    CROW_ROUTE(app, "/api/marathon")([this](const crow::request& req) {
        return guard([&] {
            const char* movies = req.url_params.get("movies");
            const char* date = req.url_params.get("date");
            std::vector<std::string> ids;
            for (const auto& id : text::split(movies ? movies : "", ','))
                if (!id.empty()) ids.push_back(id);
            auto plans = cinema.planMarathon(ids, date ? date : "", intParam(req, "people", 1),
                                             intParam(req, "maxGap", 90));
            return ok(toJsonList(plans));
        });
    });

    CROW_ROUTE(app, "/api/genres")([this] {
        json::list list;
        for (const auto& g : cinema.getGenres()) {
            json item;
            item = g;
            list.push_back(std::move(item));
        }
        return ok(json(std::move(list)));
    });

    CROW_ROUTE(app, "/api/showtimes")([this](const crow::request& req) {
        const char* movieId = req.url_params.get("movieId");
        bool all = req.url_params.get("all") != nullptr;
        return ok(toJsonList(cinema.getShowtimes(movieId ? movieId : "", !all)));
    });

    CROW_ROUTE(app, "/api/showtimes/<string>")([this](std::string id) {
        return guard([&] {
            json res;
            res["showtime"] = toJson(cinema.getShowtime(id));
            res["seats"] = toJsonList(cinema.getSeats(id));
            return ok(std::move(res));
        });
    });

    CROW_ROUTE(app, "/api/payments")([this] {
        return ok(toJsonList(cinema.getPaymentMethods()));
    });

    // ---------------- Khach hang ----------------
    CROW_ROUTE(app, "/api/bookings").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        return guard([&] {
            std::string token = tokenOf(req);
            if (!cinema.getUser(token)) return error(401, "Vui long dang nhap de dat ve");
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            std::vector<std::string> seats;
            if (body.has("seats") && body["seats"].t() == crow::json::type::List)
                for (const auto& s : body["seats"]) seats.push_back(std::string(s.s()));
            auto booking = cinema.createBooking(token, getStr(body, "showtimeId"),
                                                seats, getStr(body, "payment"));
            return ok(toJson(booking));
        });
    });

    CROW_ROUTE(app, "/api/bookings/mine")([this](const crow::request& req) {
        return guard([&] {
            std::string token = tokenOf(req);
            if (!cinema.getUser(token)) return error(401, "Vui long dang nhap");
            return ok(toJsonList(cinema.getMyBookings(token)));
        });
    });

    CROW_ROUTE(app, "/api/bookings/<string>/cancel").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req, std::string id) {
        return guard([&] {
            cinema.cancelBooking(tokenOf(req), id);
            return okMessage("Da huy ve thanh cong");
        });
    });

    // ---------------- Quan tri ----------------
    CROW_ROUTE(app, "/api/admin/rooms")([this] {
        return ok(toJsonList(cinema.getRooms()));
    });

    CROW_ROUTE(app, "/api/admin/movies").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        return guard([&] {
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            Movie m = cinema.addMovie(tokenOf(req), getStr(body, "title"), getStr(body, "genre"),
                                      static_cast<int>(getNum(body, "duration")),
                                      getStr(body, "description"), getStr(body, "poster"));
            return ok(toJson(m));
        });
    });

    CROW_ROUTE(app, "/api/admin/movies/<string>").methods(crow::HTTPMethod::Put)
    ([this](const crow::request& req, std::string id) {
        return guard([&] {
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            Movie m = cinema.updateMovie(tokenOf(req), id, getStr(body, "title"),
                                         getStr(body, "genre"),
                                         static_cast<int>(getNum(body, "duration")),
                                         getStr(body, "description"), getStr(body, "poster"));
            return ok(toJson(m));
        });
    });

    CROW_ROUTE(app, "/api/admin/movies/<string>").methods(crow::HTTPMethod::Delete)
    ([this](const crow::request& req, std::string id) {
        return guard([&] {
            cinema.deleteMovie(tokenOf(req), id);
            return okMessage("Da xoa phim");
        });
    });

    CROW_ROUTE(app, "/api/admin/showtimes").methods(crow::HTTPMethod::Post)
    ([this](const crow::request& req) {
        return guard([&] {
            auto body = crow::json::load(req.body);
            if (!body) return error(400, "Du lieu gui len khong hop le");
            auto st = cinema.addShowtime(tokenOf(req), getStr(body, "movieId"),
                                         getStr(body, "roomId"), getStr(body, "start"),
                                         getNum(body, "price"));
            return ok(toJson(st));
        });
    });

    CROW_ROUTE(app, "/api/admin/showtimes/<string>").methods(crow::HTTPMethod::Delete)
    ([this](const crow::request& req, std::string id) {
        return guard([&] {
            cinema.deleteShowtime(tokenOf(req), id);
            return okMessage("Da xoa suat chieu");
        });
    });

    CROW_ROUTE(app, "/api/admin/bookings")([this](const crow::request& req) {
        return guard([&] {
            return ok(toJsonList(cinema.getAllBookings(tokenOf(req))));
        });
    });

    CROW_ROUTE(app, "/api/admin/stats")([this](const crow::request& req) {
        return guard([&] {
            return ok(toJson(cinema.getStats(tokenOf(req))));
        });
    });

    std::cout << "======================================\n"
              << " He thong dat ve xem phim dang chay\n"
              << " Mo trinh duyet: http://localhost:" << port << "\n"
              << " Nhan Ctrl+C de tat server\n"
              << "======================================\n";
    app.port(static_cast<uint16_t>(port)).multithreaded().run();
}
