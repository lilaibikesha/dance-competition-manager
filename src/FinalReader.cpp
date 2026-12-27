#include "FinalReader.h"

#include <algorithm>
#include <sstream>

// Turns a word such as "12" into a number. Returns false if it is anything else.
static bool readNumber(const std::string& word, int& number) {
    std::istringstream stream(word);
    stream >> number;
    return !stream.fail() && stream.eof();
}

// Reads one couple's line, such as "101 1 1 2".
// Returns an empty string if it is good, or says what is wrong.
static std::string readCouple(const std::string& line, Couple& couple) {
    std::istringstream words(line);
    std::string word;
    words >> word;
    if (!readNumber(word, couple.number)) {
        return "expected a couple number, but found \"" + word + "\".";
    }
    while (words >> word) {
        int mark = 0;
        if (!readNumber(word, mark)) {
            return "couple " + std::to_string(couple.number) + " has the mark \"" + word +
                   "\", which is not a whole number.";
        }
        couple.marks.push_back(mark);
    }
    return "";
}

// Each judge must use every place once: 1, 2, 3 and so on.
// Returns an empty string if they do, or says what is wrong.
static std::string checkMarks(const Dance& dance, const std::vector<std::string>& judges) {
    int coupleCount = dance.couples.size();
    for (std::size_t judge = 0; judge < judges.size(); judge++) {
        // givenTo[3] is the couple this judge placed 3rd. 0 means nobody yet.
        std::vector<int> givenTo(coupleCount + 1, 0);

        for (const Couple& couple : dance.couples) {
            int mark = couple.marks[judge];
            std::string number = std::to_string(couple.number);
            if (mark < 1 || mark > coupleCount) {
                return "Judge " + judges[judge] + " gave couple " + number + " the mark " +
                       std::to_string(mark) + ". With " + std::to_string(coupleCount) +
                       " couples, marks go from 1 to " + std::to_string(coupleCount) + ".";
            }
            if (givenTo[mark] != 0) {
                return "Judge " + judges[judge] + " gave the mark " + std::to_string(mark) +
                       " to couples " + std::to_string(givenTo[mark]) + " and " + number +
                       ". Each judge can use a mark only once.";
            }
            givenTo[mark] = couple.number;
        }
    }
    return "";
}

// Checks the whole final. Returns an empty string if it is good.
static std::string checkFinal(const Final& final) {
    if (final.dances.empty()) {
        return "There are no dances.";
    }

    const std::vector<Couple>& firstCouples = final.dances[0].couples;
    for (const Dance& dance : final.dances) {
        if (dance.couples.empty()) {
            return dance.name + ": there are no couples.";
        }

        // The couples are sorted by number, so we can compare them one by one.
        bool sameCouples = dance.couples.size() == firstCouples.size();
        for (std::size_t i = 0; sameCouples && i < dance.couples.size(); i++) {
            sameCouples = dance.couples[i].number == firstCouples[i].number;
        }
        if (!sameCouples) {
            return dance.name + ": the couples are not the same as in " + final.dances[0].name + ".";
        }

        std::string error = checkMarks(dance, final.judges);
        if (!error.empty()) {
            return dance.name + ": " + error;
        }
    }
    return "";
}

ReadResult readFinal(const std::string& text) {
    ReadResult result;
    Final& final = result.final;

    std::istringstream lines(text);
    std::string line;
    int lineNumber = 0;

    while (std::getline(lines, line)) {
        lineNumber++;
        std::string where = "Line " + std::to_string(lineNumber) + ": ";

        // Files made on Windows have an extra character at the end of each line.
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        std::istringstream words(line);
        std::string first;
        words >> first;
        if (first.empty() || first[0] == '#') {
            continue;
        }

        if (first == "title") {
            std::getline(words >> std::ws, final.title);
        } else if (first == "judges") {
            if (!final.judges.empty()) {
                result.error = where + "the judges are already listed.";
                return result;
            }
            std::string judge;
            while (words >> judge) {
                final.judges.push_back(judge);
            }
        } else if (first == "dance") {
            Dance dance;
            std::getline(words >> std::ws, dance.name);
            final.dances.push_back(dance);
        } else {
            // Anything else must be a couple.
            Couple couple;
            std::string problem = readCouple(line, couple);
            if (!problem.empty()) {
                result.error = where + problem;
                return result;
            }
            if (couple.number < 1) {
                result.error = where + "couple numbers start at 1.";
                return result;
            }
            if (final.judges.empty() || final.dances.empty()) {
                result.error = where + "\"judges\" and \"dance\" must come before the couples.";
                return result;
            }
            if (couple.marks.size() != final.judges.size()) {
                result.error = where + "couple " + std::to_string(couple.number) + " has " +
                               std::to_string(couple.marks.size()) + " marks, but there are " +
                               std::to_string(final.judges.size()) + " judges.";
                return result;
            }
            for (const Couple& other : final.dances.back().couples) {
                if (other.number == couple.number) {
                    result.error = where + "couple " + std::to_string(couple.number) +
                                   " is already in this dance.";
                    return result;
                }
            }
            final.dances.back().couples.push_back(couple);
        }
    }

    for (Dance& dance : final.dances) {
        std::sort(dance.couples.begin(), dance.couples.end(),
                  [](const Couple& a, const Couple& b) { return a.number < b.number; });
    }

    result.error = checkFinal(final);
    return result;
}
