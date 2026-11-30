# CineBook – Hệ thống quản lý đặt vé xem phim (C++ / OOP)

Ứng dụng web đặt vé xem phim. Toàn bộ nghiệp vụ viết bằng C++ theo hướng đối tượng, giao diện chạy trên trình duyệt. Thư viện Crow đóng vai trò web server.

## 1. Cách chạy

> ⚠️ Không mở trực tiếp `index.html`. Phải chạy `cinema.exe` trước rồi mới vào http://localhost:8080

**Cách nhanh (Windows, không cần cài gì):** vào mục **Releases** bên phải trang GitHub → tải `CinemaBooking_Release.zip` → giải nén → nhấp đúp `cinema.exe` → mở http://localhost:8080

1. Đặt file `crow_all.h` (Crow v1.3.x) vào thư mục `include/`.
2. Cài Asio. Trong MSYS2 UCRT64, chạy: `pacman -S --needed mingw-w64-ucrt-x86_64-asio`
3. Trong VS Code, chạy **CMake: Delete Cache and Reconfigure**, sau đó **Build** rồi **▶ Run**.
4. Mở trình duyệt tại **http://localhost:8080**

Lần chạy đầu tiên, chương trình tự tạo dữ liệu mẫu trong thư mục `data/`.

| Tài khoản | Mật khẩu | Vai trò |
|---|---|---|
| `admin` | `admin123` | Quản trị viên |
| `khach` | `123456` | Khách hàng |

Muốn đưa dữ liệu về trạng thái ban đầu: tắt server, xóa các file trong `data/` rồi chạy lại.

## 2. Kiến trúc 3 tầng

```
Trình duyệt (web/index.html, style.css, app.js)
        │  HTTP + JSON
        ▼
WebServer      ← tầng giao diện: nhận request, gọi CinemaSystem, trả JSON
        │
        ▼
CinemaSystem   ← tầng nghiệp vụ: quản lý đối tượng bằng STL, kiểm tra quy tắc
        │
        ▼
Các lớp Model  ← Seat, Room, Movie, Showtime, Person, Booking, Ticket, Payment, DateTime
        │
        ▼
File .txt trong data/   ← đọc khi khởi động, ghi lại sau mỗi thay đổi
```

Muốn đổi giao diện (chẳng hạn sang console) thì chỉ cần thay `WebServer`. `CinemaSystem` và các lớp model giữ nguyên.

## 3. Danh sách lớp (30 lớp, 5 lớp trừu tượng)

| Lớp | File | Vai trò |
|---|---|---|
| **Seat** *(trừu tượng)* | Seat.h | Ghế, có hàm thuần ảo `getPrice()` và `getType()` |
| StandardSeat, VipSeat, CoupleSeat | Seat.h | Kế thừa Seat, mỗi loại tính giá khác nhau |
| **Person** *(trừu tượng)* | Person.h | Người dùng, có hàm thuần ảo `getRole()`, `canManageSystem()`, `toLine()` |
| Customer, Admin | Person.h | Kế thừa Person. Customer có điểm tích lũy và hạng thành viên |
| **Payment** *(trừu tượng)* | Payment.h | Thanh toán, có hàm thuần ảo `adjustment()` |
| CashPayment, CardPayment, MomoPayment | Payment.h | Tiền mặt (0đ), thẻ (+1%), MoMo (-5%, tối đa 20.000đ) |
| DateTime | DateTime.h | Ngày giờ, quá tải `+ < == <<` |
| Movie | Movie.h | Phim, đóng gói và kiểm tra dữ liệu trong setter |
| Room | Room.h | Phòng chiếu, **hợp thành** các Seat |
| Showtime | Showtime.h | Suất chiếu, **kết hợp** với Movie và Room |
| Ticket | Ticket.h | Một vé (ghế, loại ghế, giá tại thời điểm mua) |
| Booking | Booking.h | Đơn đặt vé, **hợp thành** các Ticket, quá tải `+=` |
| CinemaSystem | CinemaSystem.h | Quản lý toàn hệ thống, đọc/ghi file |
| WebServer | WebServer.h | Giao diện web, **kết hợp** với CinemaSystem |
| **SeatStrategy** *(trừu tượng)* | SeatStrategy.h | Chiến lược gợi ý ghế, hàm thuần ảo `scoreSeat()` |
| BestViewStrategy, CheapestStrategy, NearExitStrategy | SeatStrategy.h | Chấm điểm ghế theo tiêu chí: xem đẹp, rẻ nhất, gần lối ra |
| **PricingRule** *(trừu tượng)* | PricingRule.h | Luật giá, hàm thuần ảo `appliesTo()` và `apply()` |
| MorningRule, WednesdayRule, WeekendRule, AlmostFullRule | PricingRule.h | Suất sáng -20%, Thứ Tư -15%, cuối tuần +10%, sắp hết ghế +15% |
| MarathonPlanner | MarathonPlanner.h | Tìm lịch xem 2–3 phim liên tiếp (đệ quy, quay lui) |
| MoodAdvisor | MoodAdvisor.h | Gợi ý phim theo tâm trạng |

## 4. Đối chiếu với yêu cầu OOP của đề

| Yêu cầu | Thể hiện ở đâu |
|---|---|
| 1. ≥10 lớp, ≥2 lớp trừu tượng | 30 lớp. Lớp trừu tượng: `Seat`, `Person`, `Payment`, `SeatStrategy`, `PricingRule` |
| 2. Đóng gói | Thuộc tính `private`/`protected`. Setter có kiểm tra, ví dụ `Movie::setDuration()` chặn thời lượng ≤ 0 |
| 3. Quá tải toán tử | `DateTime::operator+` (cộng phút), `operator-` (số phút chênh lệch), `operator<` (so sánh giờ), `operator<<` (in ra). `Booking::operator+=` (thêm vé). `Showtime::operator<` (sắp xếp). `Seat::operator==` |
| 4. Quan hệ giữa các lớp | **Kế thừa**: Seat→VipSeat…, Person→Customer/Admin, Payment→… **Hợp thành**: Room–Seat, Booking–Ticket. **Kết hợp**: Showtime–Movie/Room, WebServer–CinemaSystem |
| 5. Đa hình, liên kết động | `seat->getPrice(base)` gọi đúng hàm của từng loại ghế. `payment->finalAmount()` gọi `adjustment()` của lớp con. `user->canManageSystem()` dùng để phân quyền. `kv.second->toLine()` khi ghi file người dùng |
| 6. STL | `std::map` (phim, phòng, suất chiếu, đơn, phiên đăng nhập), `std::vector`, `std::set` (ghế đã bán), `std::unique_ptr`, `std::sort`, `std::optional` |
| 7. Đọc/ghi file | `CinemaSystem::load*()` và `save*()`, cùng các hàm `toLine()`/`fromLine()` của từng lớp |

## 5. Chức năng sáng tạo

| Chức năng | Cách hoạt động | Điểm OOP |
|---|---|---|
| ✨ **Chọn ghế giúp tôi** | Khách chọn số người và tiêu chí. Hệ thống trượt một "cửa sổ" dọc từng hàng để tìm cụm ghế liền nhau, còn trống, có điểm trung bình cao nhất. Hàng ghế đôi tự tính 1 ghế = 2 người | Lớp trừu tượng `SeatStrategy`. Thuật toán `recommend()` viết **một lần** ở lớp cha, còn `scoreSeat()` khác nhau ở mỗi lớp con (mẫu *Template Method*). Hàm ảo `Seat::getCapacity()` |
| 🍿 **Cày phim liền mạch** | Chọn 2–3 phim và một ngày. Hệ thống thử mọi thứ tự xem (`std::next_permutation`), dùng đệ quy và quay lui để ghép các suất nối tiếp nhau, mỗi lần nghỉ 15 phút đến mức tối đa khách chọn. Sau đó đặt trọn gói, mỗi suất tự chọn ghế đẹp | Dùng lại `DateTime::operator+` và `operator-`. Lớp `MarathonPlanner` |
| 💰 **Giá vé linh hoạt** | Mỗi suất chiếu đi qua lần lượt các luật giá. Giao diện gạch giá gốc và hiện tên luật đang áp dụng | `vector<unique_ptr<PricingRule>>`, gọi `rule->appliesTo()` và `rule->apply()` qua liên kết động. Thêm luật mới chỉ cần thêm một lớp con |
| 😄 **Chọn phim theo tâm trạng** | Mỗi tâm trạng ứng với một nhóm từ khóa thể loại | Lớp `MoodAdvisor` |

## 6. Các quy tắc nghiệp vụ đã xử lý

- Không cho hai người đặt trùng một ghế. Có `std::mutex` để xử lý trường hợp nhiều người đặt cùng lúc.
- Kiểm tra **tất cả** ghế trước khi đặt, để tránh trường hợp đặt được một nửa rồi mới báo lỗi.
- Mỗi lần đặt tối đa 8 ghế. Không đặt hoặc hủy vé khi suất chiếu đã bắt đầu.
- Tài khoản Admin không được đặt vé (kiểm tra bằng `dynamic_cast<Customer*>`).
- Không thêm suất chiếu trùng giờ trong cùng một phòng, có tính 15 phút dọn phòng.
- Không xóa phim khi phim còn suất chiếu. Không xóa suất chiếu đã có vé bán ra.
- Hủy vé thì trả ghế lại và trừ điểm tích lũy.
- Dữ liệu nhập vào không được chứa ký tự `|`, vì ký tự này làm hỏng file dữ liệu.

## 7. Định dạng file dữ liệu (`data/`)

```
rooms.txt      R01|Phòng 1|8|10
movies.txt     M001|Dune: Part Two|Khoa học viễn tưởng|166|Mô tả...
users.txt      U002|khach|<hash>|Nguyễn Văn An|CUSTOMER|15
showtimes.txt  ST001|M001|R01|2026-11-29 09:00|70000
bookings.txt   B0001|U002|ST001|2026-11-28 16:02|PAID|MOMO|152950|A1:Thuong:70000,C5:VIP:91000
```

Danh sách ghế đã bán **không lưu riêng**. Khi khởi động, chương trình tính lại từ các đơn có trạng thái `PAID`, nhờ vậy không bị lệch dữ liệu.

## 8. API

| Method | Đường dẫn | Chức năng |
|---|---|---|
| POST | /api/login, /api/register, /api/logout | Tài khoản |
| GET | /api/me | Thông tin người đang đăng nhập |
| GET | /api/movies | Danh sách phim |
| GET | /api/showtimes?movieId=&all=1 | Danh sách suất chiếu |
| GET | /api/showtimes/{id} | Suất chiếu và sơ đồ ghế |
| GET | /api/payments | Phương thức thanh toán |
| POST | /api/bookings | Đặt vé |
| GET | /api/bookings/mine | Vé của tôi |
| POST | /api/bookings/{id}/cancel | Hủy vé |
| GET | /api/moods, /api/movies?mood= | Tâm trạng và lọc phim theo tâm trạng |
| GET | /api/strategies, /api/showtimes/{id}/recommend?count=&strategy= | Gợi ý ghế |
| GET | /api/marathon?movies=&date=&people=&maxGap= | Tìm lịch cày phim |
| GET | /api/admin/stats, /api/admin/bookings, /api/admin/rooms | Quản trị |
| POST/PUT/DELETE | /api/admin/movies[/{id}] | Thêm, sửa, xóa phim |
| POST/DELETE | /api/admin/showtimes[/{id}] | Thêm, xóa suất chiếu |

## 9. Câu hỏi vấn đáp thường gặp

- **Vì sao Seat là lớp trừu tượng?** Vì không tồn tại "ghế chung chung". Mỗi ghế phải thuộc một loại cụ thể và tự biết cách tính giá.
- **Bỏ `virtual` ở `getPrice` thì sao?** Hàm đang là thuần ảo (`= 0`), nên bỏ `virtual` sẽ gây lỗi biên dịch. Nếu đó là hàm thường thì `seat->getPrice()` luôn gọi phiên bản của lớp Seat, đa hình mất tác dụng.
- **Vì sao cần `virtual ~Seat()`?** Để khi `unique_ptr<Seat>` xóa một `VipSeat`, destructor của lớp con cũng được gọi.
- **Vì sao Room lưu `vector<unique_ptr<Seat>>` mà không lưu `vector<Seat>`?** Seat là lớp trừu tượng nên không tạo đối tượng được. Lưu theo giá trị còn gây *object slicing*, tức là mất phần của lớp con.
- **Hợp thành khác kết hợp thế nào?** Room *sở hữu* Seat: phòng bị xóa thì ghế mất theo. Showtime chỉ *tham chiếu* tới Movie: xóa suất chiếu thì phim vẫn còn.
- **Vì sao `operator<<` là `friend`?** Vì vế trái của phép in là `std::ostream`, không phải đối tượng của lớp. Khai báo `friend` để hàm đọc được thuộc tính private.

## 10. Bài tập tự luyện (giống yêu cầu sửa trực tiếp khi bảo vệ)

1. Thêm loại ghế `SweetboxSeat` (giá ×2.5). Sửa `Seat.h/.cpp`, `Seat::create()`, quy tắc trong `Room::buildSeats()`, và thêm màu trong `style.css`.
2. Thêm phương thức thanh toán `ZaloPayPayment`. Sửa `Payment.h/.cpp` và `CinemaSystem::getPaymentMethods()`.
3. Giảm giá cho khách hạng Vàng. Thêm hàm ảo `discountRate()` vào `Person`.
4. Thêm luật giá `LateNightRule` (suất sau 22h giảm 10%). Chỉ cần thêm một lớp con của `PricingRule` và một dòng `push_back` trong constructor của `CinemaSystem`.
5. Thêm tiêu chí chọn ghế `VipFirstStrategy` (ưu tiên ghế VIP). Thêm lớp con của `SeatStrategy` và sửa `SeatStrategy::create()`.
