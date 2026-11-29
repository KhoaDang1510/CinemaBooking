#include "MoodAdvisor.h"
#include <stdexcept>

MoodAdvisor::MoodAdvisor() {
    moods = {
        {"vui",     "Vui vẻ, thư giãn",  "😄", {"Hài", "Hoạt hình", "Gia đình", "Âm nhạc"}},
        {"hoihop",  "Hồi hộp, gay cấn",  "😱", {"Hành động", "Kinh dị", "viễn tưởng", "Khoa học", "Phiêu lưu", "Giật gân"}},
        {"camdong", "Muốn được xúc động", "🥹", {"Tâm lý", "Tình cảm", "Gia đình", "Chính kịch"}},
        {"giadinh", "Đi cùng gia đình",  "👨‍👩‍👧", {"Hoạt hình", "Gia đình", "Phiêu lưu"}},
        {"henho",   "Hẹn hò",            "💕", {"Tình cảm", "Lãng mạn", "Hài"}},
    };
}

const std::vector<Mood>& MoodAdvisor::getMoods() const { return moods; }

bool MoodAdvisor::suits(const std::string& moodCode, const Movie& movie) const {
    for (const auto& mood : moods) {
        if (mood.code != moodCode) continue;
        for (const auto& genre : movie.getGenreList())
            for (const auto& kw : mood.keywords)
                if (genre.find(kw) != std::string::npos) return true;
        return false;
    }
    throw std::invalid_argument("Tam trang khong hop le");
}
