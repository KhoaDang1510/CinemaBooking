#pragma once
#include "Showtime.h"
#include <string>
#include <vector>

// Mot lich "cay phim": cac suat noi tiep nhau
struct MarathonPlan {
    std::vector<const Showtime*> shows;
    std::vector<int> gaps;   // so phut nghi giua 2 suat lien tiep
    int totalGap = 0;
};

// ============================================================
// CHUC NANG SANG TAO 2: "Cay phim lien mach"
// Tim cac to hop suat chieu de xem 2-3 phim lien tiep trong ngay,
// moi quang nghi tu minGap den maxGap phut.
// Dung lai DateTime::operator+ va operator- da qua tai.
// ============================================================
class MarathonPlanner {
private:
    int minGap, maxGap;

    void search(const std::vector<std::string>& order, size_t index,
                const std::vector<const Showtime*>& candidates,
                MarathonPlan& current, std::vector<MarathonPlan>& results) const;
public:
    MarathonPlanner(int minGap = 15, int maxGap = 60);

    // candidates: cac suat co the chon (cung ngay, con ghe)
    std::vector<MarathonPlan> plan(const std::vector<const Showtime*>& candidates,
                                   const std::vector<std::string>& movieIds,
                                   size_t maxResults = 6) const;
};
