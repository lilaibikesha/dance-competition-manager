// Reads a final from text and checks it for mistakes.
#pragma once

#include "Scorer.h"

#include <string>
#include <vector>

// Everything that is in one file.
struct Final {
    std::string title;
    std::vector<std::string> judges;
    std::vector<Dance> dances;
};

// The answer from readFinal().
struct ReadResult {
    Final final;

    // Empty if all is well. If not, this says what is wrong and on which line.
    std::string error;
};

// The text looks like this:
//
//   title Spring Ball, Waltz final
//   judges A B C
//   dance Waltz
//   101 1 1 2
//   102 2 2 1
//
// Lines that start with # are notes. Empty lines are fine.
ReadResult readFinal(const std::string& text);
