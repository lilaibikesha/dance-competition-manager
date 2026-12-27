#include "Scorer.h"

int countMarksAtOrBetter(const Couple& couple, int place) {
    int count = 0;
    for (int mark : couple.marks) {
        if (mark <= place) {
            count++;
        }
    }
    return count;
}

// Checks if a couple already has a final place.
bool hasPlace(const Result& result, int coupleNumber) {
    for (int placedNumber : result.placing) {
        if (placedNumber == coupleNumber) {
            return true;
        }
    }
    return false;
}

Result scoreFinal(const std::vector<Couple>& couples) {
    Result result;

    // With no couples, there is nothing to score.
    if (couples.empty()) {
        return result;
    }

    // More than half of the judges. With 5 judges: 5 / 2 is 2, plus 1 is 3.
    int judgeCount = couples[0].marks.size();
    int majority = judgeCount / 2 + 1;

    // Look at 1st places, then "2nd or better", then "3rd or better", and so on.
    int coupleCount = couples.size();
    for (int place = 1; place <= coupleCount; place++) {

        // Find the couples that reach a majority at this step.
        std::vector<int> found;
        for (const Couple& couple : couples) {
            if (hasPlace(result, couple.number)) {
                continue; // Already placed, so skip this couple.
            }
            if (countMarksAtOrBetter(couple, place) >= majority) {
                found.push_back(couple.number);
            }
        }

        // One couple: it gets the next place.
        if (found.size() == 1) {
            result.placing.push_back(found[0]);
        }

        // Two or more couples: report it and stop, instead of guessing.
        if (found.size() > 1) {
            result.tieMessage = "Tie-break rule needed for couples:";
            for (int number : found) {
                result.tieMessage += " " + std::to_string(number);
            }
            return result;
        }
    }

    return result;
}
