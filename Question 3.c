#include <stdio.h>


int productCode[]   = {1, 2, 3};
char productName[][20] = {"Milk", "Bread", "Eggs"};
float productPrice[] = {52.00, 60.00, 15.00};
int productStock[]   = {30, 20, 50};
int totalProducts = 3;


int purchasedCode[100];
int purchasedQty[100];
float purchasedAmount[100];
int purchaseCount = 0;


void showStock() {
    int i; // declared outside loop
    printf("\n----- AVAILABLE STOCK -----\n");
    printf("Code\tProduct\tPrice\tStock\n");

    for(i = 0; i < totalProducts; i++) {
        printf("%d\t%s\t%.2f\t%d\n", productCode[i], productName[i], productPrice[i], productStock[i]);
    }
}

void buyProduct() {
    int code, qty, i, index;
    float total;

    printf("\nEnter Product Code to Buy: ");
    scanf("%d", &code);

    index = -1;

    for(i = 0; i < totalProducts; i++) {
        if(productCode[i] == code) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Invalid Product Code!\n");
        return;
    }

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    if(qty > productStock[index]) {
        printf("Only %d units available in stock!\n", productStock[index]);
        return;
    }

    total = qty * productPrice[index];
    printf("Total Bill for %s = %.2f\n", productName[index], total);

    productStock[index] -= qty;

    purchasedCode[purchaseCount] = code;
    purchasedQty[purchaseCount] = qty;
    purchasedAmount[purchaseCount] = total;
    purchaseCount++;
}


void showInvoice() {
    int i;
    float grandTotal = 0;

    if(purchaseCount == 0) {
        printf("\n No purchases yet!\n");
        return;
    }

    printf("\n*********** INVOICE ***********\n");
    printf("Code\tQty\tAmount\n");

    for(i = 0; i < purchaseCount; i++) {
        printf("%d\t%d\t%.2f\n", purchasedCode[i], purchasedQty[i], purchasedAmount[i]);
        grandTotal += purchasedAmount[i];
    }

    printf("------------------------------\n");
    printf("TOTAL TO PAY: %.2f\n", grandTotal);
}


int main() {
    int choice = 0;

    while(choice != 4) {
        printf("\n==== SUPERMARKET MENU ====\n");
        printf("1. Buy Product\n");
        printf("2. Show Stock\n");
        printf("3. Show Invoice\n");
        printf("4. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: buyProduct(); break;
            case 2: showStock(); break;
            case 3: showInvoice(); break;
            case 4: printf("\n Thank you! Visit Again.\n"); break;
            default: printf("Invalid Choice! Try Again.\n");
        }
    }

    return 0;
}
