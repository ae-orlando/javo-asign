#include <stdio.h>

typedef struct {
    char regNo[20];
    char name[40];
    double marks;
} Student;

static int appendStudent(const Student *student)
{
    FILE *file = fopen("students.txt", "a");

    if (file == NULL) {
        printf("Error: could not open students.txt for appending.\n");
        return 0;
    }

    fprintf(file, "%s %s %.2f\n",
            student->regNo, student->name, student->marks);

    if (fclose(file) != 0) {
        printf("Error: could not close students.txt.\n");
        return 0;
    }

    return 1;
}

int main(void)
{
    Student student;

    printf("Student registration\n");
    printf("--------------------\n");

    printf("Registration number: ");
    if (scanf("%19s", student.regNo) != 1) {
        printf("Error: invalid registration number.\n");
        return 1;
    }

    printf("Name (one word): ");
    if (scanf("%39s", student.name) != 1) {
        printf("Error: invalid name.\n");
        return 1;
    }

    printf("Examination marks: ");
    if (scanf("%lf", &student.marks) != 1) {
        printf("Error: marks must be a number.\n");
        return 1;
    }

    if (!appendStudent(&student)) {
        return 1;
    }

    printf("Record for %s saved successfully.\n", student.name);
    return 0;
}
