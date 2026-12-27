#include "Scorer.h"

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    // The marks from judges A, B, C, D and E, in that order.
    const std::vector<Couple> couples = {
        {101, {1, 1, 2, 1, 3}},
        {102, {2, 3, 1, 2, 2}},
        {103, {3, 2, 3, 3, 1}},
    };

    const Result result = scoreFinal(couples);

    std::cout << "Final results\n";
    std::cout << "-------------\n";

    for (std::size_t i = 0; i < result.placing.size(); i++) {
        std::cout << "Place " << i + 1 << ": couple " << result.placing[i] << "\n";
    }

    if (!result.tieMessage.empty()) {
        std::cout << result.tieMessage << "\n";
    }

    return 0;
}
