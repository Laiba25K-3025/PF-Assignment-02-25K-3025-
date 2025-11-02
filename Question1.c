#include <stdio.h>

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], int quantities[], int count);
void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== Liberty Books Inventory System =====\n");
        printf("1. Add New Book\n");
        printf("2. Process Sale\n");
        printf("3. Low Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                processSale(isbns, quantities, count);
                break;
            case 3:
                lowStockReport(isbns, titles, prices, quantities, count);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 4);

    return 0;
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    int isbn, i;

    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    
    for(i = 0; i < *count; i++) {
        if(isbns[i] == isbn) {
            printf("Book with this ISBN already exists!\n");
            return;
        }
    }

    isbns[*count] = isbn;

    printf("Enter Title (one word only): ");
    scanf("%s", titles[*count]);  

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, qty, i;

    printf("Enter ISBN to sell: ");
    scanf("%d", &isbn);

    for(i = 0; i < count; i++) {
        if(isbns[i] == isbn) {
            printf("Enter quantity to sell: ");
            scanf("%d", &qty);

            if(qty > quantities[i]) {
                printf("Not enough stock!\n");
            } else {
                quantities[i] -= qty;
                printf("Sale processed! Remaining stock: %d\n", quantities[i]);
            }
            return;
        }
    }

    printf("Book not found!\n");
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int i, found = 0;

    printf("\n=== Low Stock Report (less than 5 left) ===\n");

    for(i = 0; i < count; i++) {
        if(quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Stock: %d\n",
                isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }

    if(!found) {
        printf("No books are low in stock.\n");
    }
}
