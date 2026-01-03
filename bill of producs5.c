#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

struct Product {
    int pid;
    char name[30];
    int quantity;
    float price;
    float total;
};

void writeToFile() {
    FILE *fp;
    struct Product p;
    int i;

    fp = fopen("products.dat", "wb");
    if (fp == NULL) {
        printf("File cannot be opened.\n");
        return;
    }

    for (i = 0; i < MAX; i++) {
        printf("\nEnter details of Product %d\n", i + 1);

        printf("Product ID: ");
        scanf("%d", &p.pid);

        printf("Product Name: ");
        scanf("%s", p.name);

        printf("Quantity: ");
        scanf("%d", &p.quantity);

        printf("Price: ");
        scanf("%f", &p.price);

        p.total = p.quantity * p.price;

        fwrite(&p, sizeof(p), 1, fp);
    }

    fclose(fp);
    printf("\nProduct details saved successfully.\n");
}

void readFromFile() {
    FILE *fp;
    struct Product p;
    float grandTotal = 0;

    fp = fopen("products.dat", "rb");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("\n-------------------------------------------------------------\n");
    printf("PID\tName\tQty\tPrice\tTotal\n");
    printf("-------------------------------------------------------------\n");

    while (fread(&p, sizeof(p), 1, fp)) {
        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               p.pid, p.name, p.quantity, p.price, p.total);
        grandTotal += p.total;
    }

    printf("-------------------------------------------------------------\n");
    printf("Total Bill Amount = %.2f\n", grandTotal);

    fclose(fp);
}

void searchProduct() {
    FILE *fp;
    struct Product p;
    int searchId, found = 0;

    fp = fopen("products.dat", "rb");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.pid == searchId) {
            printf("\nProduct Found!\n");
            printf("Product ID: %d\n", p.pid);
            printf("Name: %s\n", p.name);
            printf("Quantity: %d\n", p.quantity);
            printf("Price: %.2f\n", p.price);
            printf("Total Price: %.2f\n", p.total);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nProduct not found.\n");
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== SHOP MANAGEMENT MENU =====");
        printf("\n1. Add Product Records");
        printf("\n2. Display Products & Total Bill");
        printf("\n3. Search Product by ID");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            writeToFile();
            break;
        case 2:
            readFromFile();
            break;
        case 3:
            searchProduct();
            break;
        case 4:
            printf("\nThank you!\n");
            break;
        default:
            printf("\nInvalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}