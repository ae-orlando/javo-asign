#include <stdio.h>

#define PATIENT_COUNT 5

typedef struct {
    int number;
    char name[80];
    int age;
    double paid;
} Patient;

static void readPatient(Patient *patient, int position)
{
    printf("\nPatient %d\n", position);
    printf("  Number      : ");
    scanf("%d", &patient->number);

    printf("  Full name   : ");
    scanf(" %79[^\n]", patient->name);

    printf("  Age         : ");
    scanf("%d", &patient->age);

    printf("  Amount paid : ");
    scanf("%lf", &patient->paid);
}

static void showPatient(const Patient *patient, int position)
{
    printf("%d. %s\n", position, patient->name);
    printf("   Number: %d | Age: %d | Paid: %.2f\n",
           patient->number, patient->age, patient->paid);
}

static double totalPaid(const Patient patients[], int count)
{
    double total = 0.0;
    int i;

    for (i = 0; i < count; i++) {
        total += patients[i].paid;
    }

    return total;
}

int main(void)
{
    Patient patients[PATIENT_COUNT];
    int i;

    printf("Enter details for %d patients.\n", PATIENT_COUNT);

    for (i = 0; i < PATIENT_COUNT; i++) {
        readPatient(&patients[i], i + 1);
    }

    printf("\nPatient records\n");
    printf("===============\n");

    for (i = 0; i < PATIENT_COUNT; i++) {
        showPatient(&patients[i], i + 1);
    }

    printf("\nTotal amount paid: %.2f\n",
           totalPaid(patients, PATIENT_COUNT));

    return 0;
}
