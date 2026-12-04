#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COURSES 20

typedef struct {
    char name[64];
    double credits;
    double points;
} Course;

/* Read a whole line so leftover input never becomes the next answer. */
static void read_line(const char *prompt, char *buffer, size_t size) {
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(buffer, size, stdin)) {
            puts("\nSession ended.");
            exit(0);
        }
        if (!strchr(buffer, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Please use a shorter entry.");
            continue;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (buffer[strspn(buffer, " \t")] != '\0') return;
        puts("Please enter a value.");
    }
}

static double read_number(const char *prompt, double low, double high, int whole) {
    char input[80];
    for (;;) {
        read_line(prompt, input, sizeof input);
        char *end;
        errno = 0;
        double value = strtod(input, &end);
        while (isspace((unsigned char)*end)) end++;
        if (!errno && *end == '\0' && isfinite(value) && value >= low &&
            value <= high && (!whole || (int)value == value)) return value;
        printf("Enter %s between %g and %g.\n", whole ? "a whole number" : "a number", low, high);
    }
}

static double print_report(const Course courses[], int count, double *total_credits) {
    double weighted_sum = 0;
    *total_credits = 0;
    puts("\nSEMESTER REPORT");
    printf("%-24s %8s %8s\n", "Course", "Credits", "Points");
    for (int i = 0; i < count; i++) {
        printf("%-24s %8.2f %8.2f\n", courses[i].name, courses[i].credits, courses[i].points);
        *total_credits += courses[i].credits;
        weighted_sum += courses[i].credits * courses[i].points;
    }
    double gpa = weighted_sum / *total_credits;
    printf("Semester GPA: %.2f / 4.00 (%g credits)\n", gpa, *total_credits);
    return weighted_sum;
}

int main(void) {
    Course courses[MAX_COURSES];
    puts("SemesterScore | GPA calculator");
    int count = (int)read_number("How many courses? ", 1, MAX_COURSES, 1);
    for (int i = 0; i < count; i++) {
        printf("\nCourse %d\n", i + 1);
        read_line("Name: ", courses[i].name, sizeof courses[i].name);
        courses[i].credits = read_number("Credits (0.25 to 12): ", 0.25, 12, 0);
        courses[i].points = read_number("Grade points (0 to 4): ", 0, 4, 0);
    }
    double credits;
    double weighted_sum = print_report(courses, count, &credits);
    double earlier = read_number("Previous GPA credits (0 to skip): ", 0, 1000, 0);
    if (earlier > 0) {
        double previous = read_number("Previous CGPA: ", 0, 4, 0);
        printf("Estimated new CGPA: %.2f / 4.00\n",
               (earlier * previous + weighted_sum) / (earlier + credits));
    }
    return 0;
}
