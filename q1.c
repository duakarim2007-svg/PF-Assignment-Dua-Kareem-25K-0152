#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int count);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0; 

    int choice;

    do {
        printf("\n--- Liberty Books Inventory System ---\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, titles, prices, quantities, bookCount);
                break;
            case 3:
                lowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}


void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);
    getchar();

    for (int i = 0; i < *count; i++) {
        if (isbns[i] == isbn) {
            printf("Book with this ISBN already exists!\n");
            return;
        }
    }

    char title[50];
    float price;
    int quantity;

    printf("Enter Title: ");
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = 0; 

    printf("Enter Price: ");
    scanf("%f", &price);
    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    
    isbns[*count] = isbn;
    strcpy(titles[*count], title);
    prices[*count] = price;
    quantities[*count] = quantity;

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    if (count == 0) {
        printf("No books in inventory.\n");
        return;
    }

    int isbn, soldQty;
    printf("Enter ISBN of book to sell: ");
    scanf("%d", &isbn);
    printf("Enter quantity sold: ");
    scanf("%d", &soldQty);

    for (int i = 0; i < count; i++) {
        if (isbns[i] == isbn) {
            if (quantities[i] >= soldQty) {
                quantities[i] -= soldQty;
                printf("Sale processed! Remaining quantity: %d\n", quantities[i]);
            } else {
                printf("Not enough stock! Only %d copies available.\n", quantities[i]);
            }
            return;
        }
    }

    printf("Book with ISBN %d not found!\n", isbn);
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    printf("\n--- Low Stock Report (Quantity < 5) ---\n");
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d, Title: %s, Price: %.2f, Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No low-stock books.\n");
    }
}
