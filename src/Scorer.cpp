#include "Scorer.h"

#include <algorithm>

int majorityOf(int judgeCount) {
    return judgeCount / 2 + 1;
}

int countMarksAtOrBetter(const Couple& couple, int place) {
    int count = 0;
    for (int mark : couple.marks) {
        if (mark <= place) {
            count++;
        }
    }
    return count;
}

int sumMarksAtOrBetter(const Couple& couple, int place) {
    int sum = 0;
    for (int mark : couple.marks) {
        if (mark <= place) {
            sum += mark;
        }
    }
    return sum;
}

// ---------- One dance ----------

// Checks if couple `a` beats couple `b` at this step.
// The bigger majority wins. If they are level, the lower sum of those marks wins.
static bool isBetterAt(const Couple& a, const Couple& b, int step) {
    int countA = countMarksAtOrBetter(a, step);
    int countB = countMarksAtOrBetter(b, step);
    if (countA != countB) {
        return countA > countB;
    }
    return sumMarksAtOrBetter(a, step) < sumMarksAtOrBetter(b, step);
}

// Finds the first step that separates two couples.
// Returns 0 if they are equal all the way down, which is a true tie.
static int findDecidingStep(const Couple& a, const Couple& b, int firstStep, int lastStep) {
    for (int step = firstStep; step <= lastStep; step++) {
        if (isBetterAt(a, b, step) || isBetterAt(b, a, step)) {
            return step;
        }
    }
    return 0;
}

// Checks if a couple already has a place in this dance.
static bool hasPlace(const std::vector<DancePlace>& results, int coupleNumber) {
    for (const DancePlace& result : results) {
        if (result.number == coupleNumber) {
            return true;
        }
    }
    return false;
}

// Gives places to the couples that reached a majority at the same step.
static void placeGroup(std::vector<Couple> group, int step, int lastStep,
                       std::vector<DancePlace>& results) {
    // Put the best couple first.
    std::sort(group.begin(), group.end(), [&](const Couple& a, const Couple& b) {
        int deciding = findDecidingStep(a, b, step, lastStep);
        return deciding != 0 && isBetterAt(a, b, deciding);
    });

    std::size_t start = 0;
    while (start < group.size()) {
        // Couples from `start` up to `end` are tied. Most of the time that is one couple.
        std::size_t end = start + 1;
        while (end < group.size() &&
               findDecidingStep(group[start], group[end], step, lastStep) == 0) {
            end++;
        }

        int tiedCount = end - start;
        bool tied = tiedCount > 1;
        int nextPlace = results.size() + 1;
        double sharedPlace = nextPlace + (tiedCount - 1) / 2.0;

        // How far down did we look to separate this couple from its neighbors?
        int decidedAt = step;
        if (tied) {
            decidedAt = lastStep;
        }
        if (start > 0) {
            decidedAt = std::max(decidedAt, findDecidingStep(group[start - 1], group[start], step, lastStep));
        }
        if (end < group.size()) {
            decidedAt = std::max(decidedAt, findDecidingStep(group[start], group[end], step, lastStep));
        }

        for (std::size_t i = start; i < end; i++) {
            results.push_back({group[i].number, sharedPlace, step, decidedAt, tied});
        }
        start = end;
    }
}

std::vector<DancePlace> scoreDance(const std::vector<Couple>& couples) {
    std::vector<DancePlace> results;

    // With no couples, there is nothing to score.
    if (couples.empty()) {
        return results;
    }

    int majority = majorityOf(couples[0].marks.size());
    int lastStep = couples.size();

    // Look at 1st places, then "2nd or better", then "3rd or better", and so on.
    for (int step = 1; step <= lastStep; step++) {

        // Find the couples that reach a majority at this step.
        std::vector<Couple> found;
        for (const Couple& couple : couples) {
            if (!hasPlace(results, couple.number) &&
                countMarksAtOrBetter(couple, step) >= majority) {
                found.push_back(couple);
            }
        }

        placeGroup(found, step, lastStep, results);
    }

    return results;
}

// ---------- The whole final ----------

// A couple's results across all the dances, used while working out the final.
struct Entry {
    FinalPlace result;
    Couple allMarks;  // The marks from every dance, put together.
};

static int countDancesAtOrBetter(const Entry& entry, int place) {
    int count = 0;
    for (double dancePlace : entry.result.dancePlaces) {
        if (dancePlace <= place) {
            count++;
        }
    }
    return count;
}

static double sumDancesAtOrBetter(const Entry& entry, int place) {
    double sum = 0;
    for (double dancePlace : entry.result.dancePlaces) {
        if (dancePlace <= place) {
            sum += dancePlace;
        }
    }
    return sum;
}

// Collects each couple's dance places, total, and marks.
static std::vector<Entry> makeEntries(const std::vector<Dance>& dances) {
    std::vector<Entry> entries;
    for (const Couple& couple : dances[0].couples) {
        entries.push_back({{couple.number, {}, 0, 0, DecidedBy::Total}, {couple.number, {}}});
    }

    for (const Dance& dance : dances) {
        std::vector<DancePlace> places = scoreDance(dance.couples);
        for (Entry& entry : entries) {
            for (const DancePlace& place : places) {
                if (place.number == entry.result.number) {
                    entry.result.dancePlaces.push_back(place.place);
                    entry.result.total += place.place;
                }
            }
            for (const Couple& couple : dance.couples) {
                if (couple.number == entry.result.number) {
                    entry.allMarks.marks.insert(entry.allMarks.marks.end(),
                                                couple.marks.begin(), couple.marks.end());
                }
            }
        }
    }
    return entries;
}

// Rule 10: more dances at this place or better wins, then the lower sum of those dances.
static bool isBetterByDances(const Entry& a, const Entry& b, int place) {
    int countA = countDancesAtOrBetter(a, place);
    int countB = countDancesAtOrBetter(b, place);
    if (countA != countB) {
        return countA > countB;
    }
    return sumDancesAtOrBetter(a, place) < sumDancesAtOrBetter(b, place);
}

// Keeps the couples that nobody else in the list beats.
template <typename IsBetter>
static std::vector<Entry> keepBest(const std::vector<Entry>& entries, IsBetter isBetter) {
    std::vector<Entry> best;
    for (const Entry& entry : entries) {
        bool beaten = false;
        for (const Entry& other : entries) {
            if (isBetter(other, entry)) {
                beaten = true;
            }
        }
        if (!beaten) {
            best.push_back(entry);
        }
    }
    return best;
}

// Rule 11: put the marks from every dance together and score them like one big dance.
static std::vector<Entry> keepBestByAllMarks(std::vector<Entry> entries, int place, int lastPlace) {
    int majority = majorityOf(entries[0].allMarks.marks.size());

    for (int step = place; step <= lastPlace && entries.size() > 1; step++) {
        std::vector<Entry> found;
        for (const Entry& entry : entries) {
            if (countMarksAtOrBetter(entry.allMarks, step) >= majority) {
                found.push_back(entry);
            }
        }
        if (!found.empty()) {
            entries = keepBest(found, [&](const Entry& a, const Entry& b) {
                return isBetterAt(a.allMarks, b.allMarks, step);
            });
        }
    }
    return entries;
}

std::vector<FinalPlace> scoreFinal(const std::vector<Dance>& dances) {
    std::vector<FinalPlace> results;
    if (dances.empty() || dances[0].couples.empty()) {
        return results;
    }

    std::vector<Entry> waiting = makeEntries(dances);
    int coupleCount = waiting.size();

    while (!waiting.empty()) {
        int nextPlace = results.size() + 1;

        // The lowest total goes next.
        std::vector<Entry> best = keepBest(waiting, [](const Entry& a, const Entry& b) {
            return a.result.total < b.result.total;
        });
        DecidedBy decidedBy = DecidedBy::Total;

        // Same total: use the tie-break rules.
        if (best.size() > 1) {
            decidedBy = DecidedBy::MoreDances;
            best = keepBest(best, [&](const Entry& a, const Entry& b) {
                return isBetterByDances(a, b, nextPlace);
            });
        }
        if (best.size() > 1) {
            decidedBy = DecidedBy::AllMarks;
            best = keepBestByAllMarks(best, nextPlace, coupleCount);
        }
        if (best.size() > 1) {
            decidedBy = DecidedBy::Tie;
        }

        // Place them, and take them off the waiting list.
        for (Entry& entry : best) {
            entry.result.place = nextPlace + (best.size() - 1) / 2.0;
            entry.result.decidedBy = decidedBy;
            results.push_back(entry.result);

            int number = entry.result.number;
            std::erase_if(waiting, [&](const Entry& other) { return other.result.number == number; });
        }
    }

    return results;
}
