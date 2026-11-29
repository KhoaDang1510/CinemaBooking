#include "CinemaSystem.h"
#include "TextUtil.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <filesystem>
#include <random>
#include <set>
#include <cmath>
#include <cctype>
#include <stdexcept>

// ============================================================
// Ham tien ich noi bo
// ============================================================
namespace {

std::vector<std::string> readLines(const std::string& file) {
    std::vector<std::string> lines;
    std::ifstream in(file);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // file tao tren Windows
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

void writeLines(const std::string& file, const std::vector<std::string>& lines) {
    std::ofstream out(file, std::ios::trunc);
    if (!out) throw std::runtime_error("Khong ghi duoc file " + file);
    for (const auto& l : lines) out << l << '\n';
}

// Sinh ma moi: tim so lon nhat dang co roi + 1. VD: M001, M002 -> M003
template <typename Map>
std::string nextId(const std::string& prefix, const Map& m, int width) {
    int maxNum = 0;
    for (const auto& kv : m) {
        const std::string& key = kv.first;
        if (key.rfind(prefix, 0) == 0) {
            try { maxNum = std::max(maxNum, std::stoi(key.substr(prefix.size()))); }
            catch (...) {}
        }
    }
    std::ostringstream oss;
    oss << prefix << std::setw(width) << std::setfill('0') << (maxNum + 1);
    return oss.str();
}

std::string randomToken() {
    static std::mt19937_64 gen(std::random_device{}());
    std::ostringstream oss;
    for (int i = 0; i < 2; ++i) oss << std::hex << std::setw(16) << std::setfill('0') << gen();
    return oss.str();
}

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

} // namespace

// ============================================================
// Khoi tao & doc/ghi file
// ============================================================
CinemaSystem::CinemaSystem(const std::string& dataDir) : dataDir(dataDir) {
    // Cac luat gia duoc ap theo thu tu nay
    pricingRules.push_back(std::make_unique<MorningRule>());
    pricingRules.push_back(std::make_unique<WednesdayRule>());
    pricingRules.push_back(std::make_unique<WeekendRule>());
    pricingRules.push_back(std::make_unique<AlmostFullRule>());
}

// Gia co ban sau khi ap tat ca luat phu hop (lam tron den 1.000d)
double CinemaSystem::finalPrice(const Showtime& st, std::vector<std::string>* applied) const {
    double price = st.getBasePrice();
    for (const auto& rule : pricingRules) {
        if (rule->appliesTo(st)) {            // lien ket dong
            price = rule->apply(price);
            if (applied) applied->push_back(rule->getName());
        }
    }
    return std::round(price / 1000) * 1000;
}

std::string CinemaSystem::path(const std::string& file) const {
    return dataDir + "/" + file;
}

void CinemaSystem::load() {
    std::lock_guard<std::mutex> lock(mtx);
    std::filesystem::create_directories(dataDir);
    if (!std::filesystem::exists(path("movies.txt"))) {
        seedSampleData();   // lan dau chay: chua co du lieu -> tao mau
        return;
    }
    loadRooms();
    loadMovies();
    loadUsers();
    loadShowtimes();   // can phim va phong da duoc doc truoc
    loadBookings();    // can suat chieu de danh dau ghe da ban
}

void CinemaSystem::loadRooms() {
    rooms.clear();
    for (const auto& line : readLines(path("rooms.txt"))) {
        Room r = Room::fromLine(line);
        std::string id = r.getId();
        rooms.emplace(id, std::move(r));
    }
}

void CinemaSystem::loadMovies() {
    movies.clear();
    for (const auto& line : readLines(path("movies.txt"))) {
        Movie m = Movie::fromLine(line);
        movies[m.getId()] = m;
    }
}

void CinemaSystem::loadUsers() {
    users.clear();
    for (const auto& line : readLines(path("users.txt"))) {
        auto p = Person::fromLine(line);
        std::string id = p->getId();
        users[id] = std::move(p);
    }
}

void CinemaSystem::loadShowtimes() {
    showtimes.clear();
    for (const auto& line : readLines(path("showtimes.txt"))) {
        auto p = text::split(line, '|');
        if (p.size() < 5) continue;
        auto m = movies.find(p[1]);
        auto r = rooms.find(p[2]);
        if (m == movies.end() || r == rooms.end()) continue;   // bo qua dong loi
        showtimes.emplace(p[0], Showtime(p[0], &m->second, &r->second,
                                         DateTime::fromString(p[3]), std::stod(p[4])));
    }
}

void CinemaSystem::loadBookings() {
    bookings.clear();
    for (const auto& line : readLines(path("bookings.txt"))) {
        Booking b = Booking::fromLine(line);
        auto st = showtimes.find(b.getShowtimeId());
        if (b.isActive() && st != showtimes.end()) {
            for (const auto& t : b.getTickets()) {
                try { st->second.bookSeat(t.getSeatCode()); } catch (...) {}
            }
        }
        bookings.emplace(b.getId(), b);
    }
}

void CinemaSystem::saveRooms() const {
    std::vector<std::string> lines;
    for (const auto& kv : rooms) lines.push_back(kv.second.toLine());
    writeLines(path("rooms.txt"), lines);
}

void CinemaSystem::saveMovies() const {
    std::vector<std::string> lines;
    for (const auto& kv : movies) lines.push_back(kv.second.toLine());
    writeLines(path("movies.txt"), lines);
}

void CinemaSystem::saveUsers() const {
    std::vector<std::string> lines;
    for (const auto& kv : users) lines.push_back(kv.second->toLine());   // goi toLine() cua lop con
    writeLines(path("users.txt"), lines);
}

void CinemaSystem::saveShowtimes() const {
    std::vector<std::string> lines;
    for (const auto& kv : showtimes) lines.push_back(kv.second.toLine());
    writeLines(path("showtimes.txt"), lines);
}

void CinemaSystem::saveBookings() const {
    std::vector<std::string> lines;
    for (const auto& kv : bookings) lines.push_back(kv.second.toLine());
    writeLines(path("bookings.txt"), lines);
}

void CinemaSystem::seedSampleData() {
    rooms.emplace("R01", Room("R01", "Phòng 1", 8, 10));
    rooms.emplace("R02", Room("R02", "Phòng 2", 6, 8));
    rooms.emplace("R03", Room("R03", "Phòng IMAX", 10, 12));

    movies["M001"] = Movie("M001", "Dune: Part Two", "Khoa học viễn tưởng", 166,
        "Paul Atreides cùng người Fremen chống lại đế chế trên hành tinh sa mạc Arrakis.");
    movies["M002"] = Movie("M002", "Inside Out 2", "Hoạt hình", 96,
        "Những cảm xúc mới xuất hiện khi Riley bước vào tuổi dậy thì.");
    movies["M003"] = Movie("M003", "Lật Mặt 7: Một Điều Ước", "Gia đình", 138,
        "Câu chuyện cảm động về người mẹ già và những người con.");
    movies["M004"] = Movie("M004", "Godzilla x Kong: The New Empire", "Hành động", 115,
        "Hai quái vật huyền thoại hợp sức trước mối đe dọa mới.");

    users["U001"] = std::make_unique<Admin>("U001", "admin",
                        Person::hashPassword("admin123"), "Quản trị viên");
    users["U002"] = std::make_unique<Customer>("U002", "khach",
                        Person::hashPassword("123456"), "Nguyễn Văn An", 0);

    // Suat chieu cho 3 ngay toi, cac khung gio cach nhau du xa de khong trung
    DateTime today = DateTime::now();
    DateTime midnight(today.getDay(), today.getMonth(), today.getYear(), 0, 0);
    struct Slot { std::string room; int minute; double price; };
    std::vector<Slot> slots = {
        {"R01", 9 * 60, 70000},  {"R01", 13 * 60, 75000}, {"R01", 17 * 60, 85000}, {"R01", 21 * 60, 85000},
        {"R02", 10 * 60, 60000}, {"R02", 14 * 60 + 30, 65000}, {"R02", 19 * 60, 75000},
        {"R03", 11 * 60, 110000}, {"R03", 18 * 60 + 30, 130000},
    };
    std::vector<std::string> movieIds = {"M001", "M002", "M003", "M004"};
    int n = 0;
    for (int day = 1; day <= 3; ++day) {
        for (const auto& s : slots) {
            std::string id = nextId("ST", showtimes, 3);
            const Movie* m = &movies[movieIds[n++ % movieIds.size()]];
            showtimes.emplace(id, Showtime(id, m, &rooms.at(s.room),
                                           midnight + (day * 24 * 60 + s.minute), s.price));
        }
    }

    saveRooms();
    saveMovies();
    saveUsers();
    saveShowtimes();
    saveBookings();
}

// ============================================================
// Ham noi bo
// ============================================================
Person* CinemaSystem::findUserByToken(const std::string& token) const {
    auto s = sessions.find(token);
    if (s == sessions.end()) return nullptr;
    auto u = users.find(s->second);
    return u == users.end() ? nullptr : u->second.get();
}

Person* CinemaSystem::requireLogin(const std::string& token) const {
    Person* p = findUserByToken(token);
    if (!p) throw std::runtime_error("Ban can dang nhap de thuc hien chuc nang nay");
    return p;
}

Person* CinemaSystem::requireAdmin(const std::string& token) const {
    Person* p = requireLogin(token);
    if (!p->canManageSystem())   // ham ao: Admin tra ve true, Customer tra ve false
        throw std::runtime_error("Chi quan tri vien moi duoc thuc hien chuc nang nay");
    return p;
}

Person* CinemaSystem::findUserByName(const std::string& username) const {
    for (const auto& kv : users)
        if (kv.second->getUsername() == username) return kv.second.get();
    return nullptr;
}

ShowtimeView CinemaSystem::makeView(const Showtime& st) const {
    std::vector<std::string> rules;
    double price = finalPrice(st, &rules);
    return ShowtimeView{
        st.getId(), st.getMovie()->getId(), st.getMovie()->getTitle(),
        st.getRoom()->getId(), st.getRoom()->getName(),
        st.getStart().toString(), st.getEnd().toString(),
        st.getBasePrice(), price, rules,
        st.getAvailableCount(), st.getRoom()->getSeatCount(),
        DateTime::now() < st.getStart()
    };
}

BookingView CinemaSystem::makeView(const Booking& b) const {
    BookingView v{b, "(Suat chieu da xoa)", "", "", "", b.getPaymentCode()};
    auto st = showtimes.find(b.getShowtimeId());
    if (st != showtimes.end()) {
        v.movieTitle = st->second.getMovie()->getTitle();
        v.roomName = st->second.getRoom()->getName();
        v.start = st->second.getStart().toString();
    }
    auto u = users.find(b.getCustomerId());
    if (u != users.end()) v.customerName = u->second->getFullName();
    try { v.paymentName = Payment::create(b.getPaymentCode())->getName(); } catch (...) {}
    return v;
}

UserView CinemaSystem::makeView(const Person& p) const {
    UserView v{p.getId(), p.getUsername(), p.getFullName(), p.getRole(), "", 0};
    if (auto c = dynamic_cast<const Customer*>(&p)) {   // chi Customer moi co diem
        v.points = c->getPoints();
        v.rank = c->getRank();
    }
    return v;
}

// ============================================================
// Tai khoan
// ============================================================
std::string CinemaSystem::login(const std::string& username, const std::string& password) {
    std::lock_guard<std::mutex> lock(mtx);
    Person* p = findUserByName(toLower(username));
    if (!p || !p->checkPassword(password))
        throw std::runtime_error("Sai ten dang nhap hoac mat khau");
    std::string token = randomToken();
    sessions[token] = p->getId();
    return token;
}

void CinemaSystem::logout(const std::string& token) {
    std::lock_guard<std::mutex> lock(mtx);
    sessions.erase(token);
}

UserView CinemaSystem::registerCustomer(const std::string& username, const std::string& password,
                                        const std::string& fullName) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string name = toLower(username);
    if (name.size() < 3 || name.size() > 20)
        throw std::invalid_argument("Ten dang nhap phai tu 3 den 20 ky tu");
    for (char c : name)
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_')
            throw std::invalid_argument("Ten dang nhap chi gom chu, so va dau _");
    if (password.size() < 6)
        throw std::invalid_argument("Mat khau phai co it nhat 6 ky tu");
    if (findUserByName(name))
        throw std::runtime_error("Ten dang nhap da ton tai");

    std::string id = nextId("U", users, 3);
    auto c = std::make_unique<Customer>(id, name, Person::hashPassword(password), fullName, 0);
    UserView v = makeView(*c);
    users[id] = std::move(c);
    saveUsers();
    return v;
}

std::optional<UserView> CinemaSystem::getUser(const std::string& token) const {
    std::lock_guard<std::mutex> lock(mtx);
    Person* p = findUserByToken(token);
    if (!p) return std::nullopt;
    return makeView(*p);
}

// ============================================================
// Xem thong tin
// ============================================================
std::vector<Movie> CinemaSystem::getMovies(const std::string& genre,
                                           const std::string& mood) const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<Movie> list;
    for (const auto& kv : movies) {
        if (!genre.empty() && !kv.second.hasGenre(genre)) continue;
        if (!mood.empty() && !moodAdvisor.suits(mood, kv.second)) continue;
        list.push_back(kv.second);
    }
    return list;
}

std::vector<std::string> CinemaSystem::getGenres() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::set<std::string> genres;   // set tu loai bo trung lap va sap xep
    for (const auto& kv : movies)
        for (const auto& g : kv.second.getGenreList()) genres.insert(g);
    return std::vector<std::string>(genres.begin(), genres.end());
}

std::vector<RoomView> CinemaSystem::getRooms() const {
    std::lock_guard<std::mutex> lock(mtx);
    std::vector<RoomView> list;
    for (const auto& kv : rooms) {
        const Room& r = kv.second;
        list.push_back({r.getId(), r.getName(), r.getRows(), r.getCols(), r.getSeatCount()});
    }
    return list;
}

std::vector<ShowtimeView> CinemaSystem::getShowtimes(const std::string& movieId,
                                                     bool onlyUpcoming) const {
    std::lock_guard<std::mutex> lock(mtx);
    DateTime now = DateTime::now();
    std::vector<const Showtime*> list;
    for (const auto& kv : showtimes) {
        const Showtime& st = kv.second;
        if (!movieId.empty() && st.getMovie()->getId() != movieId) continue;
        if (onlyUpcoming && !(now < st.getStart())) continue;
        list.push_back(&st);
    }
    // Sap xep theo gio chieu, dung operator< cua Showtime
    std::sort(list.begin(), list.end(),
              [](const Showtime* a, const Showtime* b) { return *a < *b; });
    std::vector<ShowtimeView> result;
    for (const Showtime* st : list) result.push_back(makeView(*st));
    return result;
}

ShowtimeView CinemaSystem::getShowtime(const std::string& showtimeId) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = showtimes.find(showtimeId);
    if (it == showtimes.end()) throw std::runtime_error("Khong tim thay suat chieu");
    return makeView(it->second);
}

std::vector<SeatView> CinemaSystem::getSeats(const std::string& showtimeId) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = showtimes.find(showtimeId);
    if (it == showtimes.end()) throw std::runtime_error("Khong tim thay suat chieu");
    const Showtime& st = it->second;
    double base = finalPrice(st);   // gia sau khi ap luat gia
    std::vector<SeatView> result;
    for (const auto& seat : st.getRoom()->getSeats()) {
        // seat la unique_ptr<Seat>: getType()/getPrice() goi dung lop con (da hinh)
        result.push_back({seat->getCode(), seat->getType(), seat->getRow(), seat->getCol(),
                          seat->getPrice(base), st.isBooked(seat->getCode())});
    }
    return result;
}

std::vector<PaymentView> CinemaSystem::getPaymentMethods() const {
    std::vector<PaymentView> result;
    for (const std::string code : {"CASH", "CARD", "MOMO"}) {
        auto p = Payment::create(code);
        result.push_back({p->getCode(), p->getName(), p->getNote()});
    }
    return result;
}

// ============================================================
// Khach hang: dat ve / xem ve / huy ve
// ============================================================
BookingView CinemaSystem::createBooking(const std::string& token, const std::string& showtimeId,
                                        const std::vector<std::string>& seatCodes,
                                        const std::string& paymentCode) {
    std::lock_guard<std::mutex> lock(mtx);   // chi 1 luong duoc dat ve tai 1 thoi diem
    Person* user = requireLogin(token);
    auto* customer = dynamic_cast<Customer*>(user);
    if (!customer) throw std::runtime_error("Tai khoan quan tri khong the dat ve");

    auto it = showtimes.find(showtimeId);
    if (it == showtimes.end()) throw std::runtime_error("Khong tim thay suat chieu");
    Showtime& st = it->second;
    if (!(DateTime::now() < st.getStart()))
        throw std::runtime_error("Suat chieu da bat dau, khong the dat ve");

    if (seatCodes.empty()) throw std::invalid_argument("Ban chua chon ghe nao");
    if (seatCodes.size() > 8) throw std::invalid_argument("Moi lan chi duoc dat toi da 8 ghe");
    std::set<std::string> unique(seatCodes.begin(), seatCodes.end());
    if (unique.size() != seatCodes.size()) throw std::invalid_argument("Danh sach ghe bi trung");

    auto payment = Payment::create(paymentCode);   // Cash/Card/Momo -> da hinh

    // Kiem tra TAT CA ghe truoc, tranh truong hop dat duoc 1 nua roi moi bao loi
    for (const auto& code : seatCodes) {
        if (!st.getRoom()->findSeat(code))
            throw std::invalid_argument("Ghe " + code + " khong ton tai");
        if (st.isBooked(code))
            throw std::runtime_error("Ghe " + code + " vua co nguoi khac dat, vui long chon ghe khac");
    }

    Booking b(nextId("B", bookings, 4), customer->getId(), st.getId(),
              DateTime::now(), payment->getCode());
    double base = finalPrice(st);   // tinh gia TRUOC khi danh dau ghe (luat "sap het ghe")
    for (const auto& code : seatCodes) {
        const Seat* seat = st.getRoom()->findSeat(code);
        b += Ticket(code, seat->getType(), seat->getPrice(base));   // operator+=
    }
    b.setTotal(std::round(payment->finalAmount(b.getSubtotal())));

    for (const auto& code : seatCodes) st.bookSeat(code);
    customer->addPoints(static_cast<int>(b.getTotal() / 10000));
    bookings.emplace(b.getId(), b);

    saveBookings();
    saveUsers();
    return makeView(b);
}

std::vector<BookingView> CinemaSystem::getMyBookings(const std::string& token) const {
    std::lock_guard<std::mutex> lock(mtx);
    Person* user = requireLogin(token);
    std::vector<BookingView> result;
    for (auto it = bookings.rbegin(); it != bookings.rend(); ++it)   // moi nhat truoc
        if (it->second.getCustomerId() == user->getId()) result.push_back(makeView(it->second));
    return result;
}

void CinemaSystem::cancelBooking(const std::string& token, const std::string& bookingId) {
    std::lock_guard<std::mutex> lock(mtx);
    Person* user = requireLogin(token);
    auto it = bookings.find(bookingId);
    if (it == bookings.end()) throw std::runtime_error("Khong tim thay don ve");
    Booking& b = it->second;
    if (b.getCustomerId() != user->getId() && !user->canManageSystem())
        throw std::runtime_error("Ban khong co quyen huy don ve nay");

    auto st = showtimes.find(b.getShowtimeId());
    if (st != showtimes.end() && !(DateTime::now() < st->second.getStart()))
        throw std::runtime_error("Suat chieu da bat dau, khong the huy ve");

    b.cancel();
    if (st != showtimes.end())
        for (const auto& t : b.getTickets()) st->second.releaseSeat(t.getSeatCode());

    auto owner = users.find(b.getCustomerId());
    if (owner != users.end())
        if (auto c = dynamic_cast<Customer*>(owner->second.get()))
            c->removePoints(static_cast<int>(b.getTotal() / 10000));

    saveBookings();
    saveUsers();
}

// ============================================================
// Quan tri
// ============================================================
Movie CinemaSystem::addMovie(const std::string& token, const std::string& title,
                             const std::string& genre, int duration,
                             const std::string& description, const std::string& poster) {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    Movie m(nextId("M", movies, 3), title, genre, duration, description, poster);
    movies[m.getId()] = m;
    saveMovies();
    return m;
}

Movie CinemaSystem::updateMovie(const std::string& token, const std::string& id,
                                const std::string& title, const std::string& genre,
                                int duration, const std::string& description,
                                const std::string& poster) {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    auto it = movies.find(id);
    if (it == movies.end()) throw std::runtime_error("Khong tim thay phim");
    Movie& m = it->second;
    if (duration != m.getDuration()) {
        for (const auto& kv : showtimes)
            if (kv.second.getMovie() == &m)
                throw std::runtime_error("Phim dang co suat chieu, khong the doi thoi luong");
    }
    Movie updated = m;           // sua tren ban sao: neu du lieu sai thi phim goc khong bi hong
    updated.setTitle(title);
    updated.setGenre(genre);
    updated.setDuration(duration);
    updated.setDescription(description);
    updated.setPoster(poster);
    m = updated;
    saveMovies();
    return m;
}

void CinemaSystem::deleteMovie(const std::string& token, const std::string& movieId) {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    auto it = movies.find(movieId);
    if (it == movies.end()) throw std::runtime_error("Khong tim thay phim");
    for (const auto& kv : showtimes)
        if (kv.second.getMovie() == &it->second)
            throw std::runtime_error("Phim con suat chieu, hay xoa cac suat chieu truoc");
    movies.erase(it);
    saveMovies();
}

ShowtimeView CinemaSystem::addShowtime(const std::string& token, const std::string& movieId,
                                       const std::string& roomId, const std::string& start,
                                       double price) {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    auto m = movies.find(movieId);
    if (m == movies.end()) throw std::runtime_error("Khong tim thay phim");
    auto r = rooms.find(roomId);
    if (r == rooms.end()) throw std::runtime_error("Khong tim thay phong");
    DateTime startTime = DateTime::fromString(start);
    if (!(DateTime::now() < startTime))
        throw std::invalid_argument("Gio chieu phai o tuong lai");
    if (price > 1000000) throw std::invalid_argument("Gia ve qua lon");

    Showtime st(nextId("ST", showtimes, 3), &m->second, &r->second, startTime, price);
    for (const auto& kv : showtimes) {
        if (st.overlaps(kv.second))
            throw std::runtime_error("Trung lich voi suat " + kv.second.getId() + " (" +
                                     kv.second.getMovie()->getTitle() + ", " +
                                     kv.second.getStart().toString() + ") trong cung phong");
    }
    showtimes.emplace(st.getId(), st);
    saveShowtimes();
    return makeView(st);
}

void CinemaSystem::deleteShowtime(const std::string& token, const std::string& showtimeId) {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    auto it = showtimes.find(showtimeId);
    if (it == showtimes.end()) throw std::runtime_error("Khong tim thay suat chieu");
    for (const auto& kv : bookings)
        if (kv.second.getShowtimeId() == showtimeId && kv.second.isActive())
            throw std::runtime_error("Suat chieu da co ve ban ra, khong the xoa");
    showtimes.erase(it);
    saveShowtimes();
}

std::vector<BookingView> CinemaSystem::getAllBookings(const std::string& token) const {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    std::vector<BookingView> result;
    for (auto it = bookings.rbegin(); it != bookings.rend(); ++it)
        result.push_back(makeView(it->second));
    return result;
}

Stats CinemaSystem::getStats(const std::string& token) const {
    std::lock_guard<std::mutex> lock(mtx);
    requireAdmin(token);
    Stats s;
    s.movieCount = static_cast<int>(movies.size());
    s.showtimeCount = static_cast<int>(showtimes.size());
    for (const auto& kv : users)
        if (!kv.second->canManageSystem()) ++s.customerCount;

    std::map<std::string, double> byMovie;
    for (const auto& kv : movies) byMovie[kv.second.getTitle()] = 0;
    for (const auto& kv : bookings) {
        const Booking& b = kv.second;
        if (!b.isActive()) { ++s.cancelledBookings; continue; }
        ++s.activeBookings;
        s.revenue += b.getTotal();
        s.ticketsSold += static_cast<int>(b.getTickets().size());
        auto st = showtimes.find(b.getShowtimeId());
        if (st != showtimes.end()) byMovie[st->second.getMovie()->getTitle()] += b.getTotal();
    }
    s.revenueByMovie.assign(byMovie.begin(), byMovie.end());
    std::sort(s.revenueByMovie.begin(), s.revenueByMovie.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });
    return s;
}

// ============================================================
// Chuc nang sang tao
// ============================================================
std::vector<OptionView> CinemaSystem::getSeatStrategies() const {
    std::vector<OptionView> result;
    for (const std::string code : {"BEST", "CHEAPEST", "EXIT"}) {
        auto s = SeatStrategy::create(code);
        result.push_back({s->getCode(), s->getName(), s->getNote()});
    }
    return result;
}

std::vector<std::string> CinemaSystem::recommendSeats(const std::string& showtimeId, int people,
                                                      const std::string& strategyCode) const {
    std::lock_guard<std::mutex> lock(mtx);
    auto it = showtimes.find(showtimeId);
    if (it == showtimes.end()) throw std::runtime_error("Khong tim thay suat chieu");
    auto strategy = SeatStrategy::create(strategyCode);   // BestView / Cheapest / NearExit
    return strategy->recommend(it->second, finalPrice(it->second), people);
}

std::vector<OptionView> CinemaSystem::getMoods() const {
    std::vector<OptionView> result;
    for (const auto& m : moodAdvisor.getMoods()) result.push_back({m.code, m.name, m.icon});
    return result;
}

std::vector<MarathonPlanView> CinemaSystem::planMarathon(const std::vector<std::string>& movieIds,
                                                         const std::string& date,
                                                         int people, int maxGap) const {
    std::lock_guard<std::mutex> lock(mtx);
    if (people < 1 || people > 8) throw std::invalid_argument("So nguoi phai tu 1 den 8");
    if (maxGap < 15 || maxGap > 240) throw std::invalid_argument("Thoi gian nghi toi da khong hop le");
    DateTime now = DateTime::now();
    std::vector<const Showtime*> candidates;
    for (const auto& kv : showtimes) {
        const Showtime& st = kv.second;
        if (st.getStart().dateString() != date) continue;
        if (!(now < st.getStart())) continue;
        if (st.getAvailableCount() < people) continue;
        candidates.push_back(&st);
    }
    MarathonPlanner planner(15, maxGap);
    std::vector<MarathonPlanView> result;
    for (const auto& p : planner.plan(candidates, movieIds)) {
        MarathonPlanView v{{}, p.gaps, p.totalGap};
        for (const Showtime* st : p.shows) v.shows.push_back(makeView(*st));
        result.push_back(v);
    }
    return result;
}
