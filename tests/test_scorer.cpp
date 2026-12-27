#include "Scorer.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

TEST_CASE("countMarksAtOrBetter counts the right marks") {
    const Couple couple = {102, {2, 3, 1, 2, 2}};

    CHECK(countMarksAtOrBetter(couple, 1) == 1);
    CHECK(countMarksAtOrBetter(couple, 2) == 4);
    CHECK(countMarksAtOrBetter(couple, 3) == 5);
}

TEST_CASE("scoreFinal places the example final") {
    const std::vector<Couple> couples = {
        {101, {1, 1, 2, 1, 3}},
        {102, {2, 3, 1, 2, 2}},
        {103, {3, 2, 3, 3, 1}},
    };

    const Result result = scoreFinal(couples);

    const std::vector<int> expected = {101, 102, 103};
    CHECK(result.placing == expected);
    CHECK(result.tieMessage.empty());
}

// Nobody has 3 first places. Then 201 and 202 both have 4 marks of
// "2nd or better", so they reach a majority at the same step.
TEST_CASE("scoreFinal reports a tie instead of guessing") {
    const std::vector<Couple> couples = {
        {201, {1, 1, 2, 2, 3}},
        {202, {2, 2, 1, 3, 1}},
        {203, {3, 3, 3, 1, 2}},
    };

    const Result result = scoreFinal(couples);

    CHECK(result.placing.empty());

    // The message must name both tied couples.
    CHECK(result.tieMessage.find("201") != std::string::npos);
    CHECK(result.tieMessage.find("202") != std::string::npos);
}
