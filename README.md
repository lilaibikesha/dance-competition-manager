# dance-competition-manager

A command-line program, written in C++, that scores a ballroom dance final
using the majority rule from the skating system.

## What works now

- Scores one final for one dance. The example marks are typed into the code.
- Places couples using the majority rule.
- Reports a tie clearly instead of guessing.

## How the scoring works

Each judge gives every couple a place. A couple needs a majority of the judges,
which is 3 out of 5.

1. Look at 1st places. A couple with a majority gets the next place.
2. Then look at "2nd or better", then "3rd or better", and so on.

This is the example in the program:

| Couple | Judges A to E | 1sts | 2nd or better | 3rd or better | Place |
|---|---|---|---|---|---|
| 101 | 1 1 2 1 3 | **3** | - | - | 1st |
| 102 | 2 3 1 2 2 | 1 | **4** | - | 2nd |
| 103 | 3 2 3 3 1 | 1 | 2 | **5** | 3rd |

If two couples reach a majority at the same step, the program says that a
tie-break rule is needed and stops. It does not choose between them. The full
skating system has rules for this, and they are on the roadmap.

## Stack

- C++20
- CMake
- Catch2 v3 for tests
- GitHub Actions, set up to build and test on Linux on every push

## Build

You need a C++20 compiler, CMake 3.24 or newer, and Git. The first build also
needs the internet, because CMake downloads Catch2.

```sh
cmake -S . -B build
cmake --build build
```

**On a Mac:** if you see `unknown architecture` and `MacOSX27.0.sdk` in an
error, the compiler is older than the macOS files it found. Use an older SDK:

```sh
cmake --fresh -S . -B build -DCMAKE_OSX_SYSROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk
cmake --build build
```

## Run

```sh
./build/dance_manager
```

## Test

```sh
ctest --test-dir build --output-on-failure
```

## Example output

```text
Final results
-------------
Place 1: couple 101
Place 2: couple 102
Place 3: couple 103
```

## Roadmap

1. When several couples reach a majority together, put the bigger majority first.
2. Add the remaining tie-break rules of the skating system.
3. Score a final with several dances.
4. Add registration.
5. Add heats and early rounds.
6. Save competitions in a database.
