#include <stdio.h>

void inputCustomer(char name[], char cnic[]);
void displayInventory(int productIDs[], char productNames[][30], int stock[], float price[], int count);
void addToCart(int productIDs[], char productNames[][30], int stock[], float price[], int count,
               int cartIDs[], int cartQty[], float cartPrice[], int *cartCount);
void displayBill(int cartQty[], float cartPrice[], int cartCount, float *total);
void showInvoice(char name[], char cnic[], float total, int discountApplied);

int main() {

  
    int productIDs[5] = {001, 002, 003, 004, 005};
    char productNames[5][30] = {"Milk", "Bread", "Eggs", "Rice", "Oil"};
    int stock[5] = {20, 15, 30, 25, 10};
    float price[5] = {150, 60, 15, 250, 600};

    char custName[50], custCNIC[20];

    int cartIDs[20], cartQty[20], cartCount = 0;
    float cartPrice[20];

    int choice;
    float total = 0;
    int discountApplied = 0;

    while(1) {
        printf("\n===== SUPERMARKET SYSTEM MENU =====\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Apply Promo Code\n");
        printf("6. Show Invoice\n");
        printf("7. Exit System\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                inputCustomer(custName, custCNIC);
                break;

            case 2:
                displayInventory(productIDs, productNames, stock, price, 5);
                break;

            case 3:
                addToCart(productIDs, productNames, stock, price, 5,
                          cartIDs, cartQty, cartPrice, &cartCount);
                break;

            case 4:
                displayBill(cartQty, cartPrice, cartCount, &total);
                break;

            case 5: {
                char code[20];
                printf("Enter Promo Code: ");
                scanf("%s", code);

                char correct[] = "Eid2025";
                int i, match = 1;

                for(i = 0; code[i] != '\0' || correct[i] != '\0'; i++) {
                    if(code[i] != correct[i]) {
                        match = 0;
                        break;
                    }
                }

                if(match) {
                    total = total * 0.75;
                    printf("25%% Discount Applied!\n");
                    discountApplied = 1;
                } else {
                    printf("Invalid Promo Code\n");
                }
                break;
            }

            case 6:
                showInvoice(custName, custCNIC, total, discountApplied);
                break;

            case 7:
                printf("Exiting system...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}


void inputCustomer(char name[], char cnic[]) {
    printf("Enter Customer Name (single word): ");
    scanf("%s", name);
    printf("Enter CNIC: ");
    scanf("%s", cnic);
}

void displayInventory(int productIDs[], char productNames[][30], int stock[], float price[], int count) {
    int i;
    printf("\nProductID\tName\tStock\tPrice\n");
    for(i = 0; i < count; i++) {
        printf("%03d\t\t%s\t%d\t%.2f\n", productIDs[i], productNames[i], stock[i], price[i]);
    }
}

void addToCart(int productIDs[], char productNames[][30], int stock[], float price[], int count,
               int cartIDs[], int cartQty[], float cartPrice[], int *cartCount) {
    int id, qty, i;
    printf("Enter Product ID: ");
    scanf("%d", &id);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    for(i = 0; i < count; i++) {
        if(productIDs[i] == id) {
            if(qty > stock[i]) {
                printf("Not enough stock!\n");
                return;
            }

            cartIDs[*cartCount] = id;
            cartQty[*cartCount] = qty;
            cartPrice[*cartCount] = price[i] * qty;

            stock[i] -= qty;
            (*cartCount)++;

            printf("Added to cart!\n");
            return;
        }
    }

    printf("Product not found!\n");
}

void displayBill(int cartQty[], float cartPrice[], int cartCount, float *total) {
    int i;
    *total = 0;
    for(i = 0; i < cartCount; i++) {
        *total += cartPrice[i];
    }
    printf("Total Bill: %.2f\n", *total);
}

void showInvoice(char name[], char cnic[], float total, int discountApplied) {
    printf("\n========= INVOICE =========\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("Final Bill: %.2f\n", total);

    if(discountApplied)
        printf("Discount Applied\n");
    else
        printf("No Discount\n");
}
