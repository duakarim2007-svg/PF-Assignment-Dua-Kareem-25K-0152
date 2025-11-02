#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 4
#define MAX_CART 10

int productCodes[MAX_ITEMS] = {1, 2, 3, 4};
int stock[MAX_ITEMS] = {50, 10, 20, 8};
int prices[MAX_ITEMS] = {100, 200, 300, 150};

int cartCodes[MAX_CART], cartQty[MAX_CART];
int cartCount = 0;

char customerName[50];
char customerCNIC[20];

void customerInfo();
void displayInventory();
void addItemToCart();
void updateInventory(int code, int qty);
void displayBill();
void showInvoice();

int main() {
    int choice;
    printf("===== SUPERMARKET MANAGEMENT SYSTEM =====\n");

    do {
        printf("\nMenu:\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item To Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: customerInfo(); break;
            case 2: displayInventory(); break;
            case 3: addItemToCart(); break;
            case 4: displayBill(); break;
            case 5: showInvoice(); break;
            case 6: printf("Exiting system. Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}

void customerInfo() {
    printf("\nEnter Customer Name: ");
    getchar();
    fgets(customerName, sizeof(customerName), stdin);
    customerName[strcspn(customerName, "\n")] = 0;

    printf("Enter Customer CNIC: ");
    fgets(customerCNIC, sizeof(customerCNIC), stdin);
    customerCNIC[strcspn(customerCNIC, "\n")] = 0;

    printf("Customer information recorded.\n");
}


void displayInventory() {
    printf("\nProduct Code | Quantity | Price\n");
    printf("-----------------------------------\n");
    
    for(int i = 0; i < MAX_ITEMS; i++) {
        printf("00%d          | %d        | %d\n",
               productCodes[i], stock[i], prices[i]);
    }
}

void addItemToCart() {
    int code, qty, found = 0;

    printf("\nEnter Product Code to add to cart: ");
    scanf("%d", &code);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    for(int i = 0; i < MAX_ITEMS; i++) {
        if(productCodes[i] == code) {
            found = 1;
            if(stock[i] >= qty) {
                cartCodes[cartCount] = code;
                cartQty[cartCount] = qty;
                cartCount++;

                updateInventory(code, qty);
                printf("Item added to cart and inventory updated.\n");
            } else {
                printf("Insufficient stock!\n");
            }
        }
    }
    if(!found) printf("Product not found!\n");
}

void updateInventory(int code, int qty) {
    for(int i = 0; i < MAX_ITEMS; i++) {
        if(productCodes[i] == code) {
            stock[i] -= qty;
        }
    }
}

void displayBill() {
    int total = 0;

    printf("\n--- Bill Details ---\n");
    for(int i = 0; i < cartCount; i++) {
        int code = cartCodes[i];
        int qty = cartQty[i];

        for(int j = 0; j < MAX_ITEMS; j++) {
            if(productCodes[j] == code) {
                total += qty * prices[j];
            }
        }
    }

    printf("Total Bill (without discount): %d\n", total);

    char code[20];
    printf("Do you have a promo code? (Enter or press Enter to skip): ");
    getchar();
    fgets(code, sizeof(code), stdin);
    code[strcspn(code, "\n")] = 0;

    if(strcmp(code, "Eid2025") == 0) {
        float discount = total * 0.25;
        float final = total - discount;
        printf("Promo code applied! 25%% discount\n");
        printf("Discount: %.2f\n", discount);
        printf("Final Bill: %.2f\n", final);
    } else {
        printf("No valid promo code applied.\n");
        printf("Final Bill: %d\n", total);
    }
}

void showInvoice() {
    int total = 0;
    float discount = 0, final;

    printf("\n===== INVOICE =====\n");
    printf("Customer Name: %s\n", customerName);
    printf("Customer CNIC: %s\n\n", customerCNIC);

    printf("Items Purchased:\n");
    for(int i = 0; i < cartCount; i++) {
        int code = cartCodes[i];
        int qty = cartQty[i];

        for(int j = 0; j < MAX_ITEMS; j++) {
            if(productCodes[j] == code) {
                printf("Code: 00%d | Qty: %d | Price: %d\n",
                       code, qty, prices[j]);
                total += qty * prices[j];
            }
        }
    }

    printf("\nTotal Bill (without discount): %d\n", total);
    discount = total * 0.25;
    final = total - discount;

    printf("Bill with 25%% discount (if applicable): %.2f\n", final);
    printf("============================\n");
}

