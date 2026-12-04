# Calculation and input design

## Semester GPA

For each course, the program records its credit weight and grade-point value. It computes:

`semester GPA = sum(course credits * course grade points) / sum(course credits)`

This is a weighted average: a course with more credits contributes proportionally more to the result.

## Estimated cumulative GPA

When previous GPA-bearing credits are supplied, the program combines the previous CGPA with the current semester's weighted grade-point total:

`estimated CGPA = (previous credits * previous CGPA + current weighted sum) / (previous credits + current credits)`

The estimate assumes the previous CGPA is accurate and that all entered courses count toward the GPA. It does not model institution-specific repeat-course replacement, withdrawals, pass/fail courses, or rounding policies.

## Input validation

- Course count: whole number from 1 through 20.
- Course name: non-empty line, up to 63 characters.
- Course credits: finite number from 0.25 through 12.
- Grade points: finite number from 0 through 4.
- Previous GPA credits: finite number from 0 through 1000.
- Previous CGPA: requested only when previous credits are greater than zero; finite number from 0 through 4.

The input helpers read complete lines, reject blank or overlong entries, parse numbers with `strtod`, and reject trailing non-whitespace characters, out-of-range values, and non-finite values.

## Complexity

For `n` courses, the report visits each course once:

- Time: O(n).
- Storage: O(n), with a fixed maximum of 20 course records.

## Main components

- `Course`: stores a course name, credit value, and grade points.
- `read_line()`: reads and validates non-empty text input.
- `read_number()`: parses and range-checks numeric input.
- `print_report()`: prints course details and calculates the weighted total.
- `main()`: coordinates input, reporting, and optional cumulative GPA estimation.
