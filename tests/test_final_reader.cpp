#include "FinalReader.h"

#include <catch2/catch_test_macros.hpp>

#include <string>

TEST_CASE("Reads a good final") {
    const ReadResult read = readFinal(
        "# A note\n"
        "title Spring Ball\n"
        "judges A B C\n"
        "\n"
        "dance Viennese Waltz\n"
        "102 2 2 1\n"
        "101 1 1 2\n");

    CHECK(read.error.empty());
    CHECK(read.final.title == "Spring Ball");
    CHECK(read.final.judges.size() == 3);
    REQUIRE(read.final.dances.size() == 1);
    CHECK(read.final.dances[0].name == "Viennese Waltz");
    REQUIRE(read.final.dances[0].couples.size() == 2);
    CHECK(read.final.dances[0].couples[0].number == 101);  // Sorted by number.
}

TEST_CASE("Reads files made on Windows") {
    const ReadResult read = readFinal("judges A\r\ndance Waltz\r\n101 1\r\n102 2\r\n");

    CHECK(read.error.empty());
    CHECK(read.final.dances[0].name == "Waltz");
}

TEST_CASE("Explains what is wrong with a bad final") {
    const std::string start = "judges A B C\ndance Waltz\n";

    CHECK(readFinal("").error == "There are no dances.");
    CHECK(readFinal("101 1 2 3\n").error ==
          "Line 1: \"judges\" and \"dance\" must come before the couples.");
    CHECK(readFinal(start).error == "Waltz: there are no couples.");
    CHECK(readFinal(start + "101 1 x 2\n").error ==
          "Line 3: couple 101 has the mark \"x\", which is not a whole number.");
    CHECK(readFinal(start + "101 1 1 1 99999999999\n").error ==
          "Line 3: couple 101 has the mark \"99999999999\", which is not a whole number.");
    CHECK(readFinal(start + "hello\n").error ==
          "Line 3: expected a couple number, but found \"hello\".");
    CHECK(readFinal(start + "0 1 1 1\n").error == "Line 3: couple numbers start at 1.");
    CHECK(readFinal(start + "101 1 1\n").error ==
          "Line 3: couple 101 has 2 marks, but there are 3 judges.");
    CHECK(readFinal(start + "101 1 1 1\n101 2 2 2\n").error ==
          "Line 4: couple 101 is already in this dance.");
    CHECK(readFinal(start + "101 1 1 1\n102 2 1 2\n").error ==
          "Waltz: Judge B gave the mark 1 to couples 101 and 102. Each judge can use a mark only once.");
    CHECK(readFinal(start + "101 1 1 1\n102 2 2 5\n").error ==
          "Waltz: Judge C gave couple 102 the mark 5. With 2 couples, marks go from 1 to 2.");
    CHECK(readFinal(start + "101 1 1 1\n102 2 2 2\ndance Tango\n101 1 1 1\n103 2 2 2\n").error ==
          "Tango: the couples are not the same as in Waltz.");
}
