#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    char name[50];
    float price;
    int quantity;
};

int main() {
    struct Book b[100];
    int choice, n = 0, i, id, found;

    while (1) {
        printf("\n===== BOOKSHOP MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Purchase Book\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter Book ID: ");
            scanf("%d", &b[n].id);

            printf("Enter Book Name: ");
            scanf(" %49[^\n]", b[n].name);

            printf("Enter Book Price: ");
            scanf("%f", &b[n].price);

            printf("Enter Quantity: ");
            scanf("%d", &b[n].quantity);

            n++;
            printf("Book added successfully!\n");
            break;

        case 2:
            if (n == 0) {
                printf("No books available!\n");
            } else {
                printf("\n--- Book Details ---\n");
                for (i = 0; i < n; i++) {
                    printf("\nBook ID: %d\n", b[i].id);
                    printf("Book Name: %s\n", b[i].name);
                    printf("Price: %.2f\n", b[i].price);
                    printf("Quantity: %d\n", b[i].quantity);
                }
            }
            break;

        case 3:
            printf("Enter Book ID to search: ");
            scanf("%d", &id);
            found = 0;

            for (i = 0; i < n; i++) {
                if (b[i].id == id) {
                    printf("Book Found!\n");
                    printf("Name: %s\n", b[i].name);
                    printf("Price: %.2f\n", b[i].price);
                    printf("Quantity: %d\n", b[i].quantity);
                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
            break;

        case 4:
            printf("Enter Book ID to purchase: ");
            scanf("%d", &id);
            found = 0;

            for (i = 0; i < n; i++) {
                if (b[i].id == id) {
                    found = 1;

                    if (b[i].quantity > 0) {
                        b[i].quantity--;
                        printf("Purchase successful!\n");
                        printf("Total Amount: %.2f\n", b[i].price);
                    } else {
                        printf("Book is out of stock!\n");
                    }
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
            break;

        case 5:
            printf("Thank you for visiting our bookshop!\n");
            return 0;

        default:
            printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}