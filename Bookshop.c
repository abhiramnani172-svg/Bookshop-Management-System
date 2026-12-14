#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    char title[100];
    char author[100];
    float price;
    int copies;
};

struct Book books[MAX];
int count = 0;

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void getString(char *str, int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0'; // remove newline
}

void addBook() {
    if (count >= MAX) {
        printf("Shop is full!\n");
        return;
    }
    printf("\n--- Add Book ---\n");
    printf("Enter Title: ");
    getString(books[count].title, 100);
    printf("Enter Author: ");
    getString(books[count].author, 100);
    printf("Enter Price: ");
    scanf("%f", &books[count].price);
    printf("Enter Copies: ");
    scanf("%d", &books[count].copies);
    clearInput();
    count++;
    printf("Book added successfully!\n");
}

void displayBooks() {
    if (count == 0) {
        printf("\nNo books in shop.\n");
        return;
    }
    printf("\n%-25s %-20s %-10s %-10s\n", "Title", "Author", "Price", "Copies");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-25s %-20s %-10.2f %-10d\n",
               books[i].title, books[i].author, books[i].price, books[i].copies);
    }
}

int findByTitle(char *title) {
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].title, title) == 0)
            return i;
    }
    return -1;
}

void sellBook() {
    char title[100];
    int qty;
    printf("\nEnter Title to Sell: ");
    getString(title, 100);
    int idx = findByTitle(title);
    if (idx == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("Available copies: %d\nEnter quantity to sell: ", books[idx].copies);
    scanf("%d", &qty);
    clearInput();
    if (qty <= 0 || qty > books[idx].copies) {
        printf("Not enough stock!\n");
    } else {
        books[idx].copies -= qty;
        printf("Sold %d copies. Total Bill: Rs. %.2f\n", qty, qty * books[idx].price);
        printf("Remaining copies: %d\n", books[idx].copies);
    }
}

void orderBook() {
    char title[100];
    int qty;
    printf("\nEnter Title to Order / Restock: ");
    getString(title, 100);
    int idx = findByTitle(title);
    if (idx == -1) {
        printf("Book not found! Add it first.\n");
        return;
    }
    printf("Current copies: %d\nEnter quantity to order: ", books[idx].copies);
    scanf("%d", &qty);
    clearInput();
    if (qty <= 0) {
        printf("Invalid quantity!\n");
    } else {
        books[idx].copies += qty;
        printf("Ordered successfully! New stock: %d\n", books[idx].copies);
    }
}

void searchByAuthor() {
    char author[100];
    int found = 0;
    printf("\nEnter Author Name: ");
    getString(author, 100);
    printf("\nBooks by %s:\n", author);
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].author, author) == 0) {
            printf("- %s | Price: %.2f | Copies: %d\n",
                   books[i].title, books[i].price, books[i].copies);
            found = 1;
        }
    }
    if (!found) printf("No books found for this author.\n");
}

void lowestStock() {
    if (count == 0) {
        printf("\nNo books in shop.\n");
        return;
    }
    int min = books[0].copies;
    for (int i = 1; i < count; i++) {
        if (books[i].copies < min) min = books[i].copies;
    }
    printf("\nBooks with Lowest Stock (%d copies):\n", min);
    for (int i = 0; i < count; i++) {
        if (books[i].copies == min) {
            printf("- %s by %s | Price: %.2f\n",
                   books[i].title, books[i].author, books[i].price);
        }
    }
}

void sortByPrice() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (books[j].price > books[j + 1].price) {
                struct Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
    printf("\nBooks sorted by Price (Low to High).\n");
    displayBooks();
}

void sortByTitle() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(books[j].title, books[j + 1].title) > 0) {
                struct Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
    printf("\nBooks sorted by Title (A to Z).\n");
    displayBooks();
}

void totalValue() {
    float total = 0;
    for (int i = 0; i < count; i++) {
        total += books[i].price * books[i].copies;
    }
    printf("\nTotal Value of Shop: Rs. %.2f\n", total);
}

int main() {
    int choice;
    // Sample data for demo
    strcpy(books[0].title, "C Programming");
    strcpy(books[0].author, "Dennis Ritchie");
    books[0].price = 450; books[0].copies = 5;
    strcpy(books[1].title, "Python Basics");
    strcpy(books[1].author, "Guido");
    books[1].price = 350; books[1].copies = 2;
    strcpy(books[2].title, "Java Guide");
    strcpy(books[2].author, "James Gosling");
    books[2].price = 550; books[2].copies = 10;
    count = 3;

    do {
        printf("\n===== BOOKSHOP MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Sell Book\n");
        printf("4. Order Book (Restock)\n");
        printf("5. Search by Author\n");
        printf("6. Lowest Stock Books\n");
        printf("7. Sort by Price [Level Up]\n");
        printf("8. Sort by Title [Level Up]\n");
        printf("9. Total Value of Shop [Level Up]\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: sellBook(); break;
            case 4: orderBook(); break;
            case 5: searchByAuthor(); break;
            case 6: lowestStock(); break;
            case 7: sortByPrice(); break;
            case 8: sortByTitle(); break;
            case 9: totalValue(); break;
            case 0: printf("Thank you! Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}