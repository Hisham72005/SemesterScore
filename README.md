# SemesterScore

A small C project for students who want to see how courses with different credit weights affect their semester GPA. It also estimates cumulative GPA from previous GPA-bearing credits and a previous CGPA. Runs offline in a terminal.

## Run it

Install a C11 compiler such as GCC. Extract the ZIP and open a terminal in the folder containing main.c.

Windows PowerShell with GCC:

    gcc -std=c11 -Wall -Wextra main.c -o SemesterScore.exe
    .\SemesterScore.exe

Linux or macOS:

    cc -std=c11 -Wall -Wextra main.c -o SemesterScore
    ./SemesterScore

For a quick demo you can also paste main.c into an online C compiler and select Run.

## Two-minute classroom demo

Enter 2 courses. Use Data Structures, 3 credits, 4.00 points and Digital Logic Lab, 1 credit, 3.00 points. The report shows 3.75 because (3 × 4 + 1 × 3) / 4 = 3.75. Then enter 16 previous credits and a previous CGPA of 3.50. The new estimate is (16 × 3.50 + 15) / 20 = 3.55. Try entering 5 for grade points to demonstrate validation.

## Code walkthrough (English + Bangla)

1. Course struct একই course-এর name, credits আর grade points একসাথে রাখে।
2. main() reads the course count and fills an array. Loop-এর প্রতি ধাপে একটি course যোগ হয়।
3. read_line() reads a complete answer, including spaces in a course name. read_number() checks the numerical range and asks again after invalid input.
4. print_report() প্রতিটি course-এর credits × points যোগ করে। ওই যোগফলকে মোট credits দিয়ে ভাগ করলেই semester GPA।
5. Back in main(), previous credits শূন্য হলে program শেষ হয়। বেশি হলে previous CGPA এবং এই semester-এর result দিয়ে combined estimate দেখায়।

## Assumptions

Enter grade points from your university's 4.00 scale. Include only GPA-bearing courses. The estimate uses the previous CGPA as entered, so rounding can affect the result. Repeat-course replacement policies are outside this calculation. Entries last for the current run.
