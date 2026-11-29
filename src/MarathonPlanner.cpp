#include "MarathonPlanner.h"
#include <algorithm>
#include <set>
#include <stdexcept>

MarathonPlanner::MarathonPlanner(int minGap, int maxGap) : minGap(minGap), maxGap(maxGap) {}

// De quy: chon suat cho phim thu "index" theo thu tu "order"
void MarathonPlanner::search(const std::vector<std::string>& order, size_t index,
                             const std::vector<const Showtime*>& candidates,
                             MarathonPlan& current, std::vector<MarathonPlan>& results) const {
    if (index == order.size()) {   // da chon du phim
        results.push_back(current);
        return;
    }
    for (const Showtime* st : candidates) {
        if (st->getMovie()->getId() != order[index]) continue;
        int gap = 0;
        if (!current.shows.empty()) {
            DateTime prevEnd = current.shows.back()->getEnd();
            gap = st->getStart() - prevEnd;              // operator- tra ve so phut
            if (gap < minGap || gap > maxGap) continue;
            current.gaps.push_back(gap);
        }
        current.shows.push_back(st);
        current.totalGap += gap;

        search(order, index + 1, candidates, current, results);

        // quay lui
        current.totalGap -= gap;
        current.shows.pop_back();
        if (!current.gaps.empty() && index > 0) current.gaps.pop_back();
    }
}

std::vector<MarathonPlan> MarathonPlanner::plan(const std::vector<const Showtime*>& candidates,
                                                const std::vector<std::string>& movieIds,
                                                size_t maxResults) const {
    std::set<std::string> unique(movieIds.begin(), movieIds.end());
    if (movieIds.size() < 2 || movieIds.size() > 3 || unique.size() != movieIds.size())
        throw std::invalid_argument("Hay chon 2 hoac 3 phim khac nhau");

    // Thu moi thu tu xem phim (A-B-C, A-C-B, ...)
    std::vector<std::string> order(unique.begin(), unique.end());
    std::vector<MarathonPlan> results;
    do {
        MarathonPlan current;
        search(order, 0, candidates, current, results);
    } while (std::next_permutation(order.begin(), order.end()));

    // Uu tien lich it phai cho nhat, roi den lich bat dau som hon
    std::sort(results.begin(), results.end(), [](const MarathonPlan& a, const MarathonPlan& b) {
        if (a.totalGap != b.totalGap) return a.totalGap < b.totalGap;
        return a.shows.front()->getStart() < b.shows.front()->getStart();
    });
    if (results.size() > maxResults) results.resize(maxResults);
    return results;
}
