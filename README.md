# Dance Competition Manager

Type in the judges' marks for a ballroom final and see who won, and why. You can
also judge a real professional final yourself. The scoring is written in C++ and
runs in the browser through WebAssembly.

![The results page after judging a real final](docs/results.jpg)

I'm a competitive ballroom dancer. Finals are scored with the skating system,
and most dancers never see how it decides who wins. This project works out the
result and explains every place in plain words.

## What it does

- **Score a dance:** type in marks from five judges, add or remove couples, and
  get the places with an explanation. Missing, repeated, or invalid marks get a
  clear message.
- **Judge a real final:** watch ten seconds of each of five dances and rank the six
  couples. You replace one judge on a real panel of eleven. At the end you see
  who won, what your marks changed, and why.
- **The command-line program:** reads a final from a text file and prints the
  result.
- **The rules:** majority, bigger majority, lower sum, next place down, and the
  two tie-breaks for a final with several dances.

## How I know it is right

The tests score 60 real finals (216 dances) and compare every place with the
official result. 38 of them were picked because they include a tie or a
tie-break. There are also small examples for each rule, and a test that scores
2,000 random dances.

GitHub Actions builds the project and runs the tests on every push.

## How the scoring works

Each judge gives every couple a place. A couple needs a majority of the judges:
3 out of 5, or 6 out of 11.

1. Look at 1st places. A couple with a majority gets the next place.
2. Then look at "2nd or better", then "3rd or better", and so on.
3. If several couples reach a majority together, the bigger majority goes first.
4. If those are equal, add up the marks that were counted. The lower sum goes first.
5. If the sums are equal too, look at the next place down.

For a final with several dances, each couple's places are added up and the
lowest total wins. If totals are equal, the couple with more dances at that
place or better goes first. If that is equal too, the marks from every dance are
put together and scored like one big dance.

## How the code is organized

| File | What it does |
|---|---|
| `src/Scorer.cpp` | The rules. It does not print or read files. |
| `src/FinalReader.cpp` | Reads a final from text and checks it for mistakes. |
| `src/main.cpp` | The command-line program. |
| `src/web.cpp` | Connects the C++ code to JavaScript, using Embind. |
| `web/index.html`, `web/table.js` | The page where you type in marks. |
| `web/judge.html`, `web/judge.js` | The page where you judge a real final. |
| `web/explain.js` | Puts the results into words, for both pages. It does no scoring. |
| `web/scorer.js`, `web/scorer.wasm` | The C++ code, compiled for the browser. Made by `build-web.sh`. |
| `tests/` | Tests for the rules, the file reader, and the official results. |

The program, the page, and the tests all use the same scoring code, so there is
only one version of the rules.

## Build and run

You need a C++20 compiler, CMake 3.24 or newer, and Git. The first build also
needs the internet, because CMake downloads Catch2, the test library.

```sh
cmake -S . -B build
cmake --build build
./build/dance_manager data/american-star-ball-2026.txt
```

```text
American Star Ball 2026, Open Professional Ballroom final

Couple  Waltz  Tango  Viennese Waltz  Foxtrot  Quickstep  Total  Place
167     2      1      1               1        1          6      1
145     1      2      2               2        2          9      2
146     3      3      3               3        3          15     3
173     4      4      4               4        4          20     4
143     5      5      5               5        5          25     5
106     6      6      6               6        6          30     6
```

Run the tests:

```sh
ctest --test-dir build --output-on-failure
```

**On a Mac:** if you see `unknown architecture` and `MacOSX27.0.sdk` in an
error, the compiler is older than the macOS files it found. Use an older SDK:

```sh
cmake --fresh -S . -B build -DCMAKE_OSX_SYSROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
```

## The web page

The compiled files are already in `web/`, so you can open the page without
installing anything else:

```sh
python3 -m http.server 8000 --directory web
```

Then go to <http://localhost:8000>. Opening `index.html` by double-clicking it does
not work, because browsers block WebAssembly there.

If you change the C++ code, build the web files again and commit them. You need
[Emscripten](https://emscripten.org/docs/getting_started/downloads.html), and this
was built with version 7.0.4.

```sh
./build-web.sh
node tests/test_web.js
```

## Score your own file

```text
title Spring Ball, Bronze final
judges A B C

dance Waltz
101 1 1 2
102 2 2 1
```

Each line under a dance is a couple's number and then one mark from each judge.

## Data and credits

- Marks: [NDCA Premier](https://ndcapremier.com) and the
  [Holiday Dance Classic scoresheets](https://www.comp-mngr.com/holiday2026/holiday2026_ScoresheetsByPerson.htm).
  Couples are shown by number only.
- Video: [TrueView Media](https://www.youtube.com/watch?v=NgOlFT7ZpkQ), played
  from YouTube.

## Next

Score early rounds, where judges choose who goes to the next round.
