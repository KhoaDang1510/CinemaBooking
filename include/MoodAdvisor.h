#pragma once
#include "Movie.h"
#include <string>
#include <vector>

struct Mood {
    std::string code, name, icon;
    std::vector<std::string> keywords;   // tu khoa the loai phu hop
};

// ============================================================
// CHUC NANG SANG TAO 4: Chon phim theo tam trang
// Moi tam trang ung voi mot nhom the loai phim.
// ============================================================
class MoodAdvisor {
private:
    std::vector<Mood> moods;
public:
    MoodAdvisor();
    const std::vector<Mood>& getMoods() const;
    // Phim hop tam trang neu co it nhat 1 the loai chua tu khoa cua tam trang
    bool suits(const std::string& moodCode, const Movie& movie) const;
};
