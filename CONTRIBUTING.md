# Contributing

Thanks for considering a contribution to SemesterScore.

## Development setup

- A C11-compatible compiler (GCC or Clang).
- GNU Make for the documented build commands.
- A POSIX-compatible shell to run the smoke-test script.

## Build and test

```sh
make clean
make
make test
```

The smoke tests cover a weighted semester GPA calculation, cumulative GPA estimation, and rejection of an out-of-range grade.

## Change guidelines

1. Keep the program compatible with standard C11.
2. Validate all user input and handle invalid input without undefined behavior.
3. Keep calculations and assumptions documented.
4. Add or update a regression test for behavior changes.
5. Use clear commit messages and explain the reason for non-obvious changes.

For larger changes, open an issue first to discuss the expected behavior.
