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

## How the code works

1. The `Course` structure stores the name, credits, and grade points for one course.
2. `main()` asks how many courses to include. Each time through the loop, it reads one course and adds it to the array.
3. `read_line()` reads a full line so course names can contain spaces. `read_number()` checks each numeric answer and prompts again if the entry is invalid.
4. `print_report()` multiplies each course's credits by its grade points, adds the results, and divides by the total credits to calculate the semester GPA.
5. If you enter zero previous credits, the program ends after the semester report. Otherwise, `main()` combines your previous CGPA and credits with this semester's results to estimate your new CGPA.

## Assumptions

Enter grade points from your university's 4.00 scale. Include only GPA-bearing courses. The estimate uses the previous CGPA as entered, so rounding can affect the result. Repeat-course replacement policies are outside this calculation. Entries last for the current run.
