// The command-line program: dance_manager <file>
#include "FinalReader.h"
#include "Scorer.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

static void printResults(const Final& final) {
    std::cout << final.title << "\n\n" << std::left << std::setw(8) << "Couple";
    for (const Dance& dance : final.dances) {
        std::cout << std::setw(dance.name.size() + 2) << dance.name;
    }
    std::cout << std::setw(7) << "Total" << "Place\n";

    for (const FinalPlace& couple : scoreFinal(final.dances)) {
        std::cout << std::setw(8) << couple.number;
        for (std::size_t i = 0; i < final.dances.size(); i++) {
            std::cout << std::setw(final.dances[i].name.size() + 2) << couple.dancePlaces[i];
        }
        std::cout << std::setw(7) << couple.total << couple.place;

        if (couple.decidedBy == DecidedBy::MoreDances || couple.decidedBy == DecidedBy::AllMarks) {
            std::cout << " (tie-break)";
        }
        if (couple.decidedBy == DecidedBy::Tie) {
            std::cout << " (tie)";
        }
        std::cout << "\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: dance_manager <file>\n"
                  << "Example: dance_manager data/american-star-ball-2026.txt\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Could not open " << argv[1] << "\n";
        return 1;
    }
    std::ostringstream text;
    text << file.rdbuf();

    ReadResult read = readFinal(text.str());
    if (!read.error.empty()) {
        std::cerr << argv[1] << ": " << read.error << "\n";
        return 1;
    }

    printResults(read.final);
    return 0;
}
