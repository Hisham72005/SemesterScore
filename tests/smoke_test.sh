#!/usr/bin/env sh
set -eu

program=${1:-./build/semester-score}

assert_contains() {
    output=$1
    expected=$2
    if ! printf '%s\n' "$output" | grep -F -- "$expected" >/dev/null; then
        printf 'Expected output to contain: %s\n' "$expected" >&2
        printf '\nActual output:\n%s\n' "$output" >&2
        exit 1
    fi
}

# Two weighted courses: (3 * 4.00 + 1 * 3.00) / 4 = 3.75.
# Previous CGPA: (16 * 3.50 + 15.00) / 20 = 3.55.
output=$(printf '%s\n' \
    '2' \
    'Data Structures' \
    '3' \
    '4' \
    'Digital Logic Lab' \
    '1' \
    '3' \
    '16' \
    '3.50' | "$program")

assert_contains "$output" 'Semester GPA: 3.75 / 4.00 (4 credits)'
assert_contains "$output" 'Estimated new CGPA: 3.55 / 4.00'

# An out-of-range grade is rejected, then a valid grade is accepted.
output=$(printf '%s\n' \
    '1' \
    'Algorithms' \
    '3' \
    '5' \
    '4' \
    '0' | "$program")

assert_contains "$output" 'Enter a number between 0 and 4.'
assert_contains "$output" 'Semester GPA: 4.00 / 4.00 (3 credits)'

# Zero previous credits skips the cumulative-GPA prompt.
output=$(printf '%s\n' \
    '1' \
    'Operating Systems' \
    '3' \
    '3.5' \
    '0' | "$program")

assert_contains "$output" 'Semester GPA: 3.50 / 4.00 (3 credits)'
if printf '%s\n' "$output" | grep -F 'Previous CGPA:' >/dev/null; then
    printf 'Unexpected previous-CGPA prompt when previous credits are zero.\n' >&2
    exit 1
fi

printf 'All SemesterScore smoke tests passed.\n'
