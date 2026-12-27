// Scoring for one final of one dance. Nothing in here prints.
#pragma once

#include <string>
#include <vector>

// One couple and the place each judge gave them.
// marks[0] is judge A, marks[1] is judge B, and so on.
struct Couple {
    int number;
    std::vector<int> marks;
};

// The answer from scoreFinal().
struct Result {
    // Couple numbers in order: placing[0] is 1st, placing[1] is 2nd, and so on.
    std::vector<int> placing;

    // Empty if all is well. If there is a tie, this says which couples are tied.
    std::string tieMessage;
};

// Counts how many judges gave this couple `place` or better.
// "Better" means a smaller number: 1st is better than 2nd.
int countMarksAtOrBetter(const Couple& couple, int place);

// Works out the final placing using the majority rule.
Result scoreFinal(const std::vector<Couple>& couples);
