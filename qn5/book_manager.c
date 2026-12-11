#include <stdio.h>
#include <string.h>

typedef enum {
    AVAILABLE,
    BORROWED,
    RESERVED
} BookStatus;

typedef enum {
    PRICE,
    REPLACEMENT
} CostType;

typedef union {
    double price;
    double replacementCost;
} BookInfo;

typedef struct {
    int id;
    char title[60];
    char author[60];
    BookStatus status;
    CostType costType;
    BookInfo cost;
} Book;

static const char *statusNames[] = {
    "AVAILABLE", "BORROWED", "RESERVED"
};

static const char *costNames[] = {
    "PRICE", "REPLACE"
};

static int parseBook(const char *line, Book *book)
{
    char statusText[20];
    char costText[20];
    double amount;

    if (sscanf(line, "%d %59s %59s %19s %19s %lf",
               &book->id, book->title, book->author,
               statusText, costText, &amount) != 6) {
        return 0;
    }

    if (strcmp(statusText, "AVAILABLE") == 0) {
        book->status = AVAILABLE;
    } else if (strcmp(statusText, "BORROWED") == 0) {
        book->status = BORROWED;
    } else if (strcmp(statusText, "RESERVED") == 0) {
        book->status = RESERVED;
    } else {
        return 0;
    }

    if (strcmp(costText, "PRICE") == 0) {
        book->costType = PRICE;
        book->cost.price = amount;
    } else if (strcmp(costText, "REPLACE") == 0) {
        book->costType = REPLACEMENT;
        book->cost.replacementCost = amount;
    } else {
        return 0;
    }

    return 1;
}

static void printBook(const Book *book, int position)
{
    printf("[%d] Book ID: %d\n", position, book->id);
    printf("    Title : %s\n", book->title);
    printf("    Author: %s\n", book->author);
    printf("    Status: %s\n", statusNames[book->status]);

    if (book->costType == PRICE) {
        printf("    Price : %.2f\n", book->cost.price);
    } else {
        printf("    Replacement cost: %.2f\n", book->cost.replacementCost);
    }

    printf("\n");
}

void addBook(void)
{
    Book book;
    FILE *file;
    int statusChoice;
    int costChoice;
    double amount;

    printf("\nAdd a book\n");

    printf("Book ID: ");
    if (scanf("%d", &book.id) != 1) {
        printf("Error: invalid book ID.\n");
        return;
    }

    printf("Title (one word): ");
    if (scanf("%59s", book.title) != 1) {
        printf("Error: invalid title.\n");
        return;
    }

    printf("Author (one word): ");
    if (scanf("%59s", book.author) != 1) {
        printf("Error: invalid author.\n");
        return;
    }

    printf("Status (1 = AVAILABLE, 2 = BORROWED, 3 = RESERVED): ");
    if (scanf("%d", &statusChoice) != 1 ||
        statusChoice < 1 || statusChoice > 3) {
        printf("Error: invalid status.\n");
        return;
    }
    book.status = (BookStatus)(statusChoice - 1);

    printf("Cost type (1 = price, 2 = replacement cost): ");
    if (scanf("%d", &costChoice) != 1) {
        printf("Error: invalid cost type.\n");
        return;
    }

    if (costChoice == 1) {
        book.costType = PRICE;
        printf("Price: ");
        if (scanf("%lf", &book.cost.price) != 1) {
            printf("Error: invalid price.\n");
            return;
        }
        amount = book.cost.price;
    } else if (costChoice == 2) {
        book.costType = REPLACEMENT;
        printf("Replacement cost: ");
        if (scanf("%lf", &book.cost.replacementCost) != 1) {
            printf("Error: invalid replacement cost.\n");
            return;
        }
        amount = book.cost.replacementCost;
    } else {
        printf("Error: cost type must be 1 or 2.\n");
        return;
    }

    file = fopen("library.txt", "a");

    if (file == NULL) {
        printf("Error: could not open library.txt for appending.\n");
        return;
    }

    fprintf(file, "%d %s %s %s %s %.2f\n",
            book.id, book.title, book.author,
            statusNames[book.status], costNames[book.costType], amount);

    if (fclose(file) != 0) {
        printf("Error: could not close library.txt.\n");
        return;
    }

    printf("Book %d added successfully.\n", book.id);
}

void displayBooks(void)
{
    FILE *file = fopen("library.txt", "r");
    char line[256];
    Book book;
    int count = 0;

    if (file == NULL) {
        printf("Error: could not open library.txt for reading.\n");
        return;
    }

    printf("\nLibrary records\n");
    printf("---------------\n");

    while (fgets(line, sizeof line, file) != NULL) {
        if (parseBook(line, &book)) {
            count++;
            printBook(&book, count);
        }
    }

    if (ferror(file)) {
        printf("Error while reading library.txt.\n");
    }

    fclose(file);

    if (count == 0) {
        printf("No book records found.\n");
    }
}

void searchBook(void)
{
    FILE *file = fopen("library.txt", "r");
    char line[256];
    Book book;
    int wanted;
    int found = 0;

    if (file == NULL) {
        printf("Error: could not open library.txt for reading.\n");
        return;
    }

    printf("Book ID to search: ");
    if (scanf("%d", &wanted) != 1) {
        printf("Error: invalid book ID.\n");
        fclose(file);
        return;
    }

    while (fgets(line, sizeof line, file) != NULL) {
        if (parseBook(line, &book) && book.id == wanted) {
            printf("\nMatch found:\n");
            printBook(&book, 1);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("No book with ID %d was found.\n", wanted);
    }
}

int main(void)
{
    int choice;

    while (1) {
        printf("\nBook manager\n");
        printf("1. Add a book\n");
        printf("2. Display all books\n");
        printf("3. Search for a book\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Error: invalid choice.\n");
            return 1;
        }

        switch (choice) {
        case 1:
            addBook();
            break;
        case 2:
            displayBooks();
            break;
        case 3:
            searchBook();
            break;
        case 0:
            printf("Exiting book manager.\n");
            return 0;
        default:
            printf("Invalid choice. Try again.\n");
        }
    }
}
