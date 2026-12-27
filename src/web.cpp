// The bridge between the web page and the C++ code.
// Embind (part of Emscripten) lets JavaScript call a C++ function.
// `val` is a JavaScript value that we can fill in from C++.
#include "FinalReader.h"
#include "Scorer.h"

#include <emscripten/bind.h>
#include <emscripten/val.h>

#include <string>
#include <vector>

using emscripten::val;

static val danceToJs(const Dance& dance) {
    val couples = val::array();
    for (const DancePlace& place : scoreDance(dance.couples)) {
        for (const Couple& couple : dance.couples) {
            if (couple.number != place.number) {
                continue;
            }
            // counts[0] is the number of 1st places, counts[1] is "2nd or better", and so on.
            std::vector<int> counts;
            std::vector<int> sums;
            for (std::size_t step = 1; step <= dance.couples.size(); step++) {
                counts.push_back(countMarksAtOrBetter(couple, step));
                sums.push_back(sumMarksAtOrBetter(couple, step));
            }

            val item = val::object();
            item.set("number", place.number);
            item.set("place", place.place);
            item.set("majorityAt", place.majorityAt);
            item.set("decidedAt", place.decidedAt);
            item.set("tied", place.tied);
            item.set("marks", val::array(couple.marks));
            item.set("counts", val::array(counts));
            item.set("sums", val::array(sums));
            couples.call<void>("push", item);
        }
    }

    val result = val::object();
    result.set("name", dance.name);
    result.set("couples", couples);
    return result;
}

static std::string decidedByToText(DecidedBy decidedBy) {
    switch (decidedBy) {
        case DecidedBy::Total: return "total";
        case DecidedBy::MoreDances: return "more dances";
        case DecidedBy::AllMarks: return "all marks";
        case DecidedBy::Tie: return "tie";
    }
    return "";
}

// Takes a final as text, like the files in data/. Gives back a JavaScript object with the
// results, or with only an `error` message if something is wrong with the marks.
static val scoreText(const std::string& text) {
    val result = val::object();

    const ReadResult read = readFinal(text);
    if (!read.error.empty()) {
        result.set("error", read.error);
        return result;
    }

    val dances = val::array();
    for (const Dance& dance : read.final.dances) {
        dances.call<void>("push", danceToJs(dance));
    }

    val places = val::array();
    for (const FinalPlace& couple : scoreFinal(read.final.dances)) {
        val item = val::object();
        item.set("number", couple.number);
        item.set("place", couple.place);
        item.set("total", couple.total);
        item.set("dancePlaces", val::array(couple.dancePlaces));
        item.set("decidedBy", decidedByToText(couple.decidedBy));
        places.call<void>("push", item);
    }

    result.set("title", read.final.title);
    result.set("judges", val::array(read.final.judges));
    result.set("majority", majorityOf(read.final.judges.size()));
    result.set("dances", dances);
    result.set("places", places);
    return result;
}

// Gives JavaScript a function called scoreText.
EMSCRIPTEN_BINDINGS(scorer) {
    emscripten::function("scoreText", &scoreText);
}
