#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "inventory.dat"
#define MAX_PRODUCTS 100
#define MAX_CART 20

typedef struct {
    int id;
    char name[50];
    double price;
    int stock;
} Product;

typedef struct {
    int id;
    char name[50];
    double price;
    int quantity;
    double subtotal;
} CartItem;

// Function Prototypes
void addProduct();
void viewInventory();
void searchProduct();
void processMultiItemSale();
void restockProduct();
int loadInventory(Product list[]);
void saveInventory(Product list[], int count);
void clearInputBuffer();

int main() {
    int choice;

    while (1) {
        printf("\n============================================\n");
        printf("       SHOP INVENTORY & POS SYSTEM (C)      \n");
        printf("============================================\n");
        printf("1. Add New Product\n");
        printf("2. View Inventory & Low-Stock Alerts\n");
        printf("3. Search Product by Name\n");
        printf("4. Process Customer Sale (Multi-Item POS)\n");
        printf("5. Restock Existing Product\n");
        printf("6. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Please enter a number (1-6).\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewInventory(); break;
            case 3: searchProduct(); break;
            case 4: processMultiItemSale(); break;
            case 5: restockProduct(); break;
            case 6:
                printf("Exiting Shop POS. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Try again.\n");
        }
    }
    return 0;
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int loadInventory(Product list[]) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) return 0;

    int count = fread(list, sizeof(Product), MAX_PRODUCTS, fp);
    fclose(fp);
    return count;
}

void saveInventory(Product list[], int count) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error: Could not open %s for writing!\n", FILE_NAME);
        return;
    }
    fwrite(list, sizeof(Product), count, fp);
    fclose(fp);
}

void addProduct() {
    Product list[MAX_PRODUCTS];
    int count = loadInventory(list);

    if (count >= MAX_PRODUCTS) {
        printf("Inventory storage full!\n");
        return;
    }

    Product p;
    p.id = (count == 0) ? 101 : list[count - 1].id + 1;

    printf("Enter product name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = '\0';

    if (strlen(p.name) == 0) {
        printf("Product name cannot be empty.\n");
        return;
    }

    printf("Enter unit price (KES): ");
    if (scanf("%lf", &p.price) != 1 || p.price <= 0) {
        clearInputBuffer();
        printf("Invalid price. Must be greater than 0.\n");
        return;
    }

    printf("Enter initial stock quantity: ");
    if (scanf("%d", &p.stock) != 1 || p.stock < 0) {
        clearInputBuffer();
        printf("Invalid stock quantity.\n");
        return;
    }
    clearInputBuffer();

    list[count] = p;
    saveInventory(list, count + 1);
    printf("Product '%s' added! Assigned ID: %d\n", p.name, p.id);
}

void viewInventory() {
    Product list[MAX_PRODUCTS];
    int count = loadInventory(list);

    if (count == 0) {
        printf("\nInventory is empty. Choose option 1 to add products.\n");
        return;
    }

    double totalStockValue = 0;
    printf("\n%-6s | %-22s | %-12s | %-8s | %s\n", "ID", "Product Name", "Price (KES)", "Stock", "Status");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        totalStockValue += list[i].price * list[i].stock;
        const char *status = (list[i].stock == 0) ? "OUT OF STOCK" :
                             (list[i].stock <= 5) ? "LOW STOCK!" : "OK";
        printf("%-6d | %-22s | %12.2f | %-8d | %s\n",
               list[i].id, list[i].name, list[i].price, list[i].stock, status);
    }
    printf("------------------------------------------------------------------------\n");
    printf("Total Inventory Valuation: KES %.2f\n", totalStockValue);
}

void searchProduct() {
    Product list[MAX_PRODUCTS];
    int count = loadInventory(list);
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    char query[50];
    printf("Enter product name to search: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    int matches = 0;
    printf("\n--- Search Results ---\n");
    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, query) != NULL) {
            printf("ID: %d | %s | KES %.2f | Stock: %d\n",
                   list[i].id, list[i].name, list[i].price, list[i].stock);
            matches++;
        }
    }
    if (matches == 0) {
        printf("No products matched '%s'.\n", query);
    }
}

void processMultiItemSale() {
    Product list[MAX_PRODUCTS];
    int count = loadInventory(list);

    if (count == 0) {
        printf("\nNo products available to sell.\n");
        return;
    }

    CartItem cart[MAX_CART];
    int cartCount = 0;
    double grandTotal = 0.0;

    viewInventory();

    while (cartCount < MAX_CART) {
        int id, qty, found = -1;
        printf("\nEnter Product ID to add to cart (or 0 to checkout): ");
        if (scanf("%d", &id) != 1) {
            clearInputBuffer();
            printf("Invalid ID.\n");
            continue;
        }
        if (id == 0) break;

        for (int i = 0; i < count; i++) {
            if (list[i].id == id) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            clearInputBuffer();
            printf("Product ID %d not found.\n", id);
            continue;
        }

        printf("Enter quantity for %s (Available: %d): ", list[found].name, list[found].stock);
        if (scanf("%d", &qty) != 1 || qty <= 0) {
            clearInputBuffer();
            printf("Invalid quantity.\n");
            continue;
        }
        clearInputBuffer();

        if (qty > list[found].stock) {
            printf("Insufficient stock! Only %d left.\n", list[found].stock);
            continue;
        }

        list[found].stock -= qty;
        cart[cartCount].id = list[found].id;
        strcpy(cart[cartCount].name, list[found].name);
        cart[cartCount].price = list[found].price;
        cart[cartCount].quantity = qty;
        cart[cartCount].subtotal = list[found].price * qty;
        grandTotal += cart[cartCount].subtotal;
        cartCount++;

        printf("Added %d x %s to cart. Running Total: KES %.2f\n", qty, list[found].name, grandTotal);
    }

    if (cartCount == 0) {
        printf("Sale cancelled (cart empty).\n");
        return;
    }

    saveInventory(list, count);

    printf("\n============================================\n");
    printf("              CUSTOMER RECEIPT              \n");
    printf("============================================\n");
    for (int i = 0; i < cartCount; i++) {
        printf("%-20s x%-3d  KES %10.2f\n", cart[i].name, cart[i].quantity, cart[i].subtotal);
    }
    printf("--------------------------------------------\n");
    printf("GRAND TOTAL:               KES %10.2f\n", grandTotal);
    printf("============================================\n");
}

void restockProduct() {
    Product list[MAX_PRODUCTS];
    int count = loadInventory(list);
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }

    viewInventory();
    int id, addQty, found = -1;

    printf("\nEnter Product ID to restock: ");
    if (scanf("%d", &id) != 1) {
        clearInputBuffer();
        printf("Invalid ID.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        clearInputBuffer();
        printf("Product ID %d not found.\n", id);
        return;
    }

    printf("Enter quantity to add to %s: ", list[found].name);
    if (scanf("%d", &addQty) != 1 || addQty <= 0) {
        clearInputBuffer();
        printf("Invalid quantity.\n");
        return;
    }
    clearInputBuffer();

    list[found].stock += addQty;
    saveInventory(list, count);
    printf("Restocked! New stock for %s: %d\n", list[found].name, list[found].stock);
}

