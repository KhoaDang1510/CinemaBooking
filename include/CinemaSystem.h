#pragma once
#include "Room.h"
#include "Movie.h"
#include "Showtime.h"
#include "Person.h"
#include "Booking.h"
#include "Payment.h"
#include <map>
#include <vector>
#include <string>
#include <memory>
#include <mutex>
#include <optional>

// ---- Cac struct "view": du lieu da gom san de giao dien hien thi ----
struct SeatView {
    std::string code, type;
    int row, col;
    double price;
    bool booked;
};

struct ShowtimeView {
    std::string id, movieId, movieTitle, roomId, roomName, start, end;
    double basePrice;
    int available, total;
    bool upcoming;
};

struct BookingView {
    Booking booking;
    std::string movieTitle, roomName, start, customerName, paymentName;
};

struct UserView {
    std::string id, username, fullName, role, rank;
    int points;
};

struct RoomView {
    std::string id, name;
    int rows, cols, seatCount;
};

struct PaymentView {
    std::string code, name, note;
};

struct Stats {
    double revenue = 0;
    int ticketsSold = 0, activeBookings = 0, cancelledBookings = 0;
    int movieCount = 0, showtimeCount = 0, customerCount = 0;
    std::vector<std::pair<std::string, double>> revenueByMovie;
};

// ============================================================
// Lop CinemaSystem: "bo nao" cua chuong trinh.
// - Quan ly tat ca doi tuong bang cac cau truc STL (map, vector, set)
// - Xu ly nghiep vu: dang nhap, dat ve, huy ve, them phim/suat chieu...
// - Doc/ghi du lieu xuong file trong thu muc data/
// Giao dien (web) chi goi cac ham public cua lop nay.
// ============================================================
class CinemaSystem {
private:
    std::string dataDir;
    std::map<std::string, Room> rooms;
    std::map<std::string, Movie> movies;
    std::map<std::string, std::unique_ptr<Person>> users;   // da hinh: Customer / Admin
    std::map<std::string, Showtime> showtimes;
    std::map<std::string, Booking> bookings;
    std::map<std::string, std::string> sessions;            // token -> userId
    mutable std::mutex mtx;   // khoa: web chay nhieu luong, tranh 2 nguoi dat cung 1 ghe

    // ---- Doc / ghi file ----
    std::string path(const std::string& file) const;
    void loadRooms();
    void loadMovies();
    void loadUsers();
    void loadShowtimes();
    void loadBookings();
    void saveRooms() const;
    void saveMovies() const;
    void saveUsers() const;
    void saveShowtimes() const;
    void saveBookings() const;
    void seedSampleData();   // tao du lieu mau lan chay dau tien

    // ---- Ham noi bo (goi khi da khoa mtx) ----
    Person* findUserByToken(const std::string& token) const;
    Person* requireLogin(const std::string& token) const;
    Person* requireAdmin(const std::string& token) const;
    Person* findUserByName(const std::string& username) const;
    ShowtimeView makeView(const Showtime& st) const;
    BookingView makeView(const Booking& b) const;
    UserView makeView(const Person& p) const;

public:
    explicit CinemaSystem(const std::string& dataDir);
    void load();

    // ---- Tai khoan ----
    std::string login(const std::string& username, const std::string& password);
    void logout(const std::string& token);
    UserView registerCustomer(const std::string& username, const std::string& password,
                              const std::string& fullName);
    std::optional<UserView> getUser(const std::string& token) const;

    // ---- Xem thong tin (khong can dang nhap) ----
    std::vector<Movie> getMovies(const std::string& genre = "") const;   // genre rong = tat ca
    std::vector<std::string> getGenres() const;                          // cac the loai, khong trung
    std::vector<RoomView> getRooms() const;
    std::vector<ShowtimeView> getShowtimes(const std::string& movieId, bool onlyUpcoming) const;
    ShowtimeView getShowtime(const std::string& showtimeId) const;
    std::vector<SeatView> getSeats(const std::string& showtimeId) const;
    std::vector<PaymentView> getPaymentMethods() const;

    // ---- Khach hang ----
    BookingView createBooking(const std::string& token, const std::string& showtimeId,
                              const std::vector<std::string>& seatCodes,
                              const std::string& paymentCode);
    std::vector<BookingView> getMyBookings(const std::string& token) const;
    void cancelBooking(const std::string& token, const std::string& bookingId);

    // ---- Quan tri ----
    Movie addMovie(const std::string& token, const std::string& title, const std::string& genre,
                   int duration, const std::string& description, const std::string& poster);
    Movie updateMovie(const std::string& token, const std::string& id, const std::string& title,
                      const std::string& genre, int duration, const std::string& description,
                      const std::string& poster);
    void deleteMovie(const std::string& token, const std::string& movieId);
    ShowtimeView addShowtime(const std::string& token, const std::string& movieId,
                             const std::string& roomId, const std::string& start, double price);
    void deleteShowtime(const std::string& token, const std::string& showtimeId);
    std::vector<BookingView> getAllBookings(const std::string& token) const;
    Stats getStats(const std::string& token) const;
};
