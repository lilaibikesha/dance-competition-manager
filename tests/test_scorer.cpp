// Small examples, one for each rule.
#include "Scorer.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <random>
#include <vector>

// Finds one couple's place in a dance.
static double placeOf(const std::vector<DancePlace>& results, int number) {
    for (const DancePlace& result : results) {
        if (result.number == number) {
            return result.place;
        }
    }
    return 0;
}

TEST_CASE("Counts and sums use only the marks at that place or better") {
    const Couple couple = {102, {2, 3, 1, 2, 2}};

    CHECK(countMarksAtOrBetter(couple, 1) == 1);
    CHECK(countMarksAtOrBetter(couple, 2) == 4);
    CHECK(countMarksAtOrBetter(couple, 3) == 5);
    CHECK(sumMarksAtOrBetter(couple, 2) == 7);
}

TEST_CASE("No couples gives no results") {
    CHECK(scoreDance({}).empty());
    CHECK(scoreFinal({}).empty());
}

TEST_CASE("A majority of judges decides the place") {
    const std::vector<DancePlace> results = scoreDance({
        {101, {1, 1, 2, 1, 3}},
        {102, {2, 3, 1, 2, 2}},
        {103, {3, 2, 3, 3, 1}},
    });

    CHECK(placeOf(results, 101) == 1);
    CHECK(placeOf(results, 102) == 2);
    CHECK(placeOf(results, 103) == 3);
}

// Nobody has three 1sts. At "2nd or better", 101 has 5 judges and 102 has 3.
TEST_CASE("The bigger majority goes first") {
    const std::vector<DancePlace> results = scoreDance({
        {101, {2, 2, 2, 1, 1}},
        {102, {1, 1, 3, 2, 3}},
        {103, {3, 3, 1, 3, 2}},
    });

    CHECK(placeOf(results, 101) == 1);
    CHECK(placeOf(results, 102) == 2);
}

// Both have 3 judges at "2nd or better". 101's marks add up to 4, and 102's to 5.
TEST_CASE("With equal majorities, the lower sum goes first") {
    const std::vector<DancePlace> results = scoreDance({
        {101, {1, 1, 2, 3, 4}},
        {102, {2, 2, 1, 4, 3}},
        {103, {3, 3, 3, 1, 2}},
        {104, {4, 4, 4, 2, 1}},
    });

    CHECK(placeOf(results, 101) == 1);
    CHECK(placeOf(results, 102) == 2);
    CHECK(results[0].decidedAt == 2);
}

// Equal at "2nd or better" (3 judges, sum 5). At "3rd or better", 101 has 5 judges and 102 has 3.
TEST_CASE("If the sums are equal too, the next place down decides") {
    const std::vector<DancePlace> results = scoreDance({
        {101, {1, 2, 2, 3, 3}},
        {102, {2, 1, 4, 2, 4}},
        {103, {3, 4, 1, 4, 1}},
        {104, {4, 3, 3, 1, 2}},
    });

    CHECK(placeOf(results, 101) == 1);
    CHECK(placeOf(results, 102) == 2);
    CHECK(results[0].majorityAt == 2);
    CHECK(results[0].decidedAt == 3);
}

// 201 and 202 have the same marks in a different order, so no rule can separate them.
TEST_CASE("Couples that are equal all the way share the place") {
    const std::vector<DancePlace> results = scoreDance({
        {201, {1, 1, 2, 2, 3}},
        {202, {2, 2, 1, 3, 1}},
        {203, {3, 3, 3, 1, 2}},
    });

    CHECK(placeOf(results, 201) == 1.5);
    CHECK(placeOf(results, 202) == 1.5);
    CHECK(placeOf(results, 203) == 3);
    CHECK(results[0].tied);
}

// Both total 6. 101 won two dances and 102 won one.
TEST_CASE("In a final, equal totals go to the couple with more dances at that place") {
    const std::vector<Couple> firstWins = {
        {101, {1, 1, 1}}, {102, {2, 2, 2}}, {103, {3, 3, 3}}, {104, {4, 4, 4}}};
    const std::vector<Couple> firstIsLast = {
        {101, {4, 4, 4}}, {102, {2, 2, 2}}, {103, {1, 1, 1}}, {104, {3, 3, 3}}};

    const std::vector<FinalPlace> results = scoreFinal({
        {"Waltz", firstWins}, {"Tango", firstWins}, {"Foxtrot", firstIsLast}});

    CHECK(results[0].number == 101);
    CHECK(results[0].total == 6);
    CHECK(results[1].number == 102);
    CHECK(results[1].total == 6);
    CHECK(results[0].decidedBy == DecidedBy::MoreDances);
}

// One win and one 2nd place each. 101 won by 3 judges to 0, and 102 won by 2 to 1.
TEST_CASE("If that is equal too, the marks from every dance decide") {
    const std::vector<FinalPlace> results = scoreFinal({
        {"Waltz", {{101, {1, 1, 1}}, {102, {2, 2, 2}}}},
        {"Tango", {{101, {2, 2, 1}}, {102, {1, 1, 2}}}},
    });

    CHECK(results[0].number == 101);
    CHECK(results[0].decidedBy == DecidedBy::AllMarks);
}

// Some things must be true for any marks, so try a lot of random ones.
TEST_CASE("Random finals always give sensible places") {
    std::mt19937 random(2026);  // A fixed seed, so the test is the same every time.

    for (int round = 0; round < 2000; round++) {
        const int coupleCount = 2 + random() % 7;
        const int judgeCount = 3 + 2 * (random() % 5);

        std::vector<Couple> couples;
        std::vector<int> places;
        for (int i = 1; i <= coupleCount; i++) {
            couples.push_back({i, {}});
            places.push_back(i);
        }
        for (int judge = 0; judge < judgeCount; judge++) {
            std::shuffle(places.begin(), places.end(), random);
            for (int i = 0; i < coupleCount; i++) {
                couples[i].marks.push_back(places[i]);
            }
        }

        const std::vector<DancePlace> results = scoreDance(couples);

        // Every couple is placed, and 1 + 2 + 3 + ... adds up, even with ties.
        double total = 0;
        for (const DancePlace& result : results) {
            total += result.place;
        }
        REQUIRE(results.size() == couples.size());
        REQUIRE(total == coupleCount * (coupleCount + 1) / 2.0);

        // The order of the couples in the list must not matter.
        std::shuffle(couples.begin(), couples.end(), random);
        const std::vector<DancePlace> shuffled = scoreDance(couples);
        for (const Couple& couple : couples) {
            REQUIRE(placeOf(results, couple.number) == placeOf(shuffled, couple.number));
        }
    }
}
