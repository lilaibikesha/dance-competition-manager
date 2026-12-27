// The rules of the skating system. Nothing in here prints or reads files.
#pragma once

#include <string>
#include <vector>

// One couple and the place each judge gave them in one dance.
struct Couple {
    int number;
    std::vector<int> marks;
};

// One dance: its name and every couple in it.
struct Dance {
    std::string name;
    std::vector<Couple> couples;
};

// Where a couple came in one dance.
struct DancePlace {
    int number;
    double place;    // Couples that tie share a place. A tie for 1st and 2nd is 1.5.
    int majorityAt;  // The step where they reached a majority: 2 means "2nd or better".
    int decidedAt;   // The step that settled their place. Later than majorityAt if it was close.
    bool tied;
};

// What settled a couple's place in the whole final.
enum class DecidedBy { Total, MoreDances, AllMarks, Tie };

// Where a couple came in the whole final.
struct FinalPlace {
    int number;
    std::vector<double> dancePlaces;  // One place for each dance.
    double total;                     // The dance places added up. Lowest is best.
    double place;
    DecidedBy decidedBy;
};

// More than half of the judges. With 11 judges it is 6.
int majorityOf(int judgeCount);

// Counts how many judges gave this couple `place` or better.
// "Better" means a smaller number: 1st is better than 2nd.
int countMarksAtOrBetter(const Couple& couple, int place);

// Adds up the marks that are `place` or better.
int sumMarksAtOrBetter(const Couple& couple, int place);

// Scores one dance. The answer is in order, best couple first.
std::vector<DancePlace> scoreDance(const std::vector<Couple>& couples);

// Scores a final with one or more dances. The answer is in order, best couple first.
// Every dance must have the same couples.
std::vector<FinalPlace> scoreFinal(const std::vector<Dance>& dances);
