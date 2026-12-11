#include <ctype.h>
#include <stdio.h>

typedef enum {
    PASS,
    FAIL,
    SUPPLEMENTARY,
    ABSENT
} ExamStatus;

static ExamStatus classify(double marks)
{
    if (marks >= 50.0) {
        return PASS;
    }
    if (marks >= 40.0) {
        return SUPPLEMENTARY;
    }
    return FAIL;
}

static const char *statusLabel(ExamStatus status)
{
    switch (status) {
    case PASS:
        return "PASS";
    case FAIL:
        return "FAIL";
    case SUPPLEMENTARY:
        return "SUPPLEMENTARY";
    case ABSENT:
        return "ABSENT";
    default:
        return "UNKNOWN";
    }
}

int main(void)
{
    ExamStatus status;
    double marks;
    char sat;

    printf("Did the student sit the examination? (Y/N): ");
    if (scanf(" %c", &sat) != 1) {
        printf("Error: invalid answer.\n");
        return 1;
    }

    sat = (char)toupper((unsigned char)sat);

    if (sat == 'N') {
        status = ABSENT;
    } else if (sat == 'Y') {
        printf("Enter marks: ");
        if (scanf("%lf", &marks) != 1) {
            printf("Error: marks must be a number.\n");
            return 1;
        }
        status = classify(marks);
    } else {
        printf("Error: answer Y or N.\n");
        return 1;
    }

    printf("Examination status: %s\n", statusLabel(status));
    return 0;
}
