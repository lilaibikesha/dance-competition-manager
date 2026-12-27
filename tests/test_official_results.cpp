// Scores real finals and checks every place against the official result.
#include "Scorer.h"

#include <catch2/catch_test_macros.hpp>

#include <fstream>
#include <string>
#include <vector>

// OFFICIAL_RESULTS is the path to official_results.txt. CMake fills it in.
TEST_CASE("Matches the official results of real finals") {
    std::ifstream file(OFFICIAL_RESULTS);
    REQUIRE(file);

    int finalCount = 0;
    std::string word;
    while (file >> word) {
        if (word[0] == '#') {
            std::getline(file, word);  // Skip the rest of a note.
            continue;
        }
        REQUIRE(word == "final");
        finalCount++;
        INFO("Final number " << finalCount);

        int danceCount = 0;
        int coupleCount = 0;
        int judgeCount = 0;
        file >> danceCount >> coupleCount >> judgeCount;

        // Read the marks, and check each dance.
        std::vector<Dance> dances;
        for (int d = 0; d < danceCount; d++) {
            INFO("Dance number " << d + 1);
            Dance dance = {"Dance", {}};
            std::vector<double> official(coupleCount);
            for (int c = 0; c < coupleCount; c++) {
                Couple couple = {c, std::vector<int>(judgeCount)};
                for (int& mark : couple.marks) {
                    file >> mark;
                }
                file >> official[c];
                dance.couples.push_back(couple);
            }
            for (const DancePlace& result : scoreDance(dance.couples)) {
                INFO("Couple number " << result.number + 1);
                REQUIRE(result.place == official[result.number]);
            }
            dances.push_back(dance);
        }

        // Check the overall result.
        file >> word;
        REQUIRE(word == "overall");
        std::vector<double> official(coupleCount);
        for (double& place : official) {
            file >> place;
        }
        REQUIRE(file);
        for (const FinalPlace& result : scoreFinal(dances)) {
            INFO("Couple number " << result.number + 1 << ", overall");
            REQUIRE(result.place == official[result.number]);
        }
    }

    REQUIRE(finalCount >= 60);
}
