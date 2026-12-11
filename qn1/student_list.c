#include <stdio.h>

int main(void)
{
    FILE *file = fopen("students.txt", "r");
    char line[256];
    char regNo[20];
    char name[40];
    double marks;
    int count = 0;

    if (file == NULL) {
        printf("Error: students.txt could not be opened.\n");
        printf("Run the registration program first.\n");
        return 1;
    }

    printf("%-20s %-30s %8s\n", "Registration", "Name", "Marks");
    printf("------------------------------------------------------------\n");

    while (fgets(line, sizeof line, file) != NULL) {
        if (sscanf(line, "%19s %39s %lf", regNo, name, &marks) == 3) {
            printf("%-20s %-30s %8.2f\n", regNo, name, marks);
            count++;
        }
    }

    if (ferror(file)) {
        printf("Error while reading students.txt.\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    if (count == 0) {
        printf("No student records found.\n");
    } else {
        printf("\n%d record(s) displayed.\n", count);
    }

    return 0;
}
