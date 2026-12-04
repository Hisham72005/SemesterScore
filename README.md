# SemesterScore

[![C build and tests](https://github.com/Hisham72005/SemesterScore/actions/workflows/ci.yml/badge.svg)](https://github.com/Hisham72005/SemesterScore/actions/workflows/ci.yml)

A small, dependency-light **C11 command-line GPA calculator**. SemesterScore calculates a credit-weighted semester GPA and can estimate a cumulative GPA when previous GPA-bearing credits and CGPA are provided.

It runs locally in a terminal and keeps each calculation in the current session.

## Features

- Calculate semester GPA across up to 20 courses.
- Account for different course credit weights.
- Optionally estimate a new CGPA from previous credits and CGPA.
- Accept course names containing spaces.
- Validate numeric input, ranges, blank entries, and non-finite values.
- Build with GCC or Clang on Linux, macOS, or Windows.

## Tech stack

- **Language:** C11
- **Build:** Make or a direct compiler command
- **Dependencies:** C standard library and the platform math library
- **Automation:** GitHub Actions (GCC and Clang)

## Quick start

### Requirements

- GCC or Clang with C11 support.
- GNU Make for the Makefile commands (optional).

### Build and run with Make

```sh
git clone https://github.com/Hisham72005/SemesterScore.git
cd SemesterScore
make
./build/semester-score
```

### Build directly

Linux or macOS:

```sh
cc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o SemesterScore -lm
./SemesterScore
```

Windows PowerShell with GCC:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c -o SemesterScore.exe
.\SemesterScore.exe
```

## Example calculation

Suppose a semester contains:

| Course | Credits | Grade points |
|---|---:|---:|
| Data Structures | 3 | 4.00 |
| Digital Logic Lab | 1 | 3.00 |

The semester GPA is:

`(3 × 4.00 + 1 × 3.00) / (3 + 1) = 3.75`

If the previous record is 16 GPA-bearing credits at a 3.50 CGPA, the estimate becomes:

`(16 × 3.50 + 15.00) / (16 + 4) = 3.61`

The program displays results to two decimal places.

## Input rules

| Input | Accepted range |
|---|---|
| Number of courses | 1–20, whole number |
| Course name | Non-empty, up to 63 characters |
| Course credits | 0.25–12 |
| Grade points | 0–4 |
| Previous GPA credits | 0–1000 |
| Previous CGPA | 0–4, when previous credits are greater than zero |

Enter grade points using the 4.00 scale. Include only courses that count toward your institution's GPA.

## How it works

1. `main()` collects the course count and course details.
2. `read_line()` reads full text lines, including names with spaces.
3. `read_number()` parses and validates numeric entries.
4. `print_report()` calculates the weighted grade-point total and semester GPA.
5. If previous GPA credits are provided, `main()` combines the previous record with the current semester to estimate CGPA.

See [docs/algorithm.md](docs/algorithm.md) for the formulas, validation rules, and complexity analysis.

## Project structure

```text
SemesterScore/
├── .github/
│   └── workflows/
│       └── ci.yml
├── docs/
│   └── algorithm.md
├── tests/
│   └── smoke_test.sh
├── .gitignore
├── CONTRIBUTING.md
├── Makefile
├── README.md
└── main.c
```

## Run tests

```sh
make clean
make test
```

The smoke tests check weighted GPA, cumulative GPA estimation, and invalid grade-point handling. GitHub Actions runs the build and tests with both GCC and Clang on pushes and pull requests.

## Current limitations

- The application is terminal-based and does not save records between runs.
- It assumes a 4.00 grade-point scale.
- It does not apply university-specific repeat-course, withdrawal, or pass/fail rules.
- CGPA is an estimate based on the values entered; institutional rounding policies may produce a different official result.

## Planned improvements

- Support configurable grading scales.
- Save and reload semester records.
- Add unit tests for calculation and input helpers.
- Add export to CSV.
- Add a separate interface after the calculation logic is covered by tests.

These are planned enhancements, not features currently implemented.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for development setup and contribution guidelines.
