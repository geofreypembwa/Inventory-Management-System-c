#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "data.txt"
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    float price;
    int quantity;
} Item;

Item *items = NULL;
int count = 0;
int capacity = 2;

// ---------- FUNCTION DECLARATIONS ----------
void menu();
void addItem();
void viewItems();
void searchItem();
void updateItem();
void deleteItem();
void totalValue();
void save();
void load();
void resize();
void clearInput();

// ---------- CLEAR INPUT BUFFER ----------
void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// ---------- RESIZE MEMORY ----------
void resize() {
    capacity *= 2;
    Item *temp = realloc(items, capacity * sizeof(Item));

    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    items = temp;
}

// ---------- ADD ITEM ----------
void addItem() {
    if (count == capacity) resize();

    printf("Enter item name: ");
    if (scanf(" %49[^\n]", items[count].name) != 1) {
        printf("Invalid name!\n");
        clearInput();
        return;
    }

    printf("Enter price: ");
    if (scanf("%f", &items[count].price) != 1 || items[count].price < 0) {
        printf("Invalid price!\n");
        clearInput();
        return;
    }

    printf("Enter quantity: ");
    if (scanf("%d", &items[count].quantity) != 1 || items[count].quantity < 0) {
        printf("Invalid quantity!\n");
        clearInput();
        return;
    }

    count++;
    printf("Item added successfully!\n");
}

// ---------- VIEW ----------
void viewItems() {
    if (count == 0) {
        printf("No items available!\n");
        return;
    }

    printf("\n======= INVENTORY =======\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %-20s | Price: %8.2f | Qty: %3d\n",
               i + 1,
               items[i].name,
               items[i].price,
               items[i].quantity);
    }
}

// ---------- SEARCH ----------
void searchItem() {
    char search[MAX_NAME];
    printf("Enter item name: ");
    if (scanf(" %49[^\n]", search) != 1) {
        printf("Invalid name!\n");
        clearInput();
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, search) == 0) {
            printf("Found: %s | Price: %.2f | Qty: %d\n",
                   items[i].name,
                   items[i].price,
                   items[i].quantity);
            return;
        }
    }

    printf("Item not found!\n");
}

// ---------- UPDATE ----------
void updateItem() {
    int pos;

    printf("Enter item number to update: ");
    if (scanf("%d", &pos) != 1 || pos < 1 || pos > count) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    printf("Enter new name: ");
    if (scanf(" %49[^\n]", items[pos - 1].name) != 1) {
        printf("Invalid name!\n");
        clearInput();
        return;
    }

    printf("Enter new price: ");
    if (scanf("%f", &items[pos - 1].price) != 1 || items[pos - 1].price < 0) {
        printf("Invalid price!\n");
        clearInput();
        return;
    }

    printf("Enter new quantity: ");
    if (scanf("%d", &items[pos - 1].quantity) != 1 || items[pos - 1].quantity < 0) {
        printf("Invalid quantity!\n");
        clearInput();
        return;
    }

    printf("Item updated!\n");
}

// ---------- DELETE ----------
void deleteItem() {
    int pos;

    printf("Enter item number to delete: ");
    if (scanf("%d", &pos) != 1 || pos < 1 || pos > count) {
        printf("Invalid input!\n");
        clearInput();
        return;
    }

    for (int i = pos - 1; i < count - 1; i++) {
        items[i] = items[i + 1];
    }

    count--;
    printf("Item deleted!\n");
}

// ---------- TOTAL VALUE ----------
void totalValue() {
    float total = 0;

    for (int i = 0; i < count; i++) {
        total += items[i].price * items[i].quantity;
    }

    printf("Total Inventory Value: %.2f\n", total);
}

// ---------- SAVE ----------
void save() {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %.2f %d\n",
                items[i].name,
                items[i].price,
                items[i].quantity);
    }

    fclose(fp);
}

// ---------- LOAD ----------
// Each saved line has the form:  <name> <price> <quantity>
// Names can contain spaces, so read from the end of the line.
void load() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) return;

    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL) {
        // remove the trailing newline
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0') continue;

        // Last space separates the name from the quantity
        char *last = strrchr(line, ' ');
        if (last == NULL) continue;
        int quantity = atoi(last + 1);
        *last = '\0';

        // Previous space separates the name from the price
        char *prev = strrchr(line, ' ');
        if (prev == NULL) continue;
        float price = (float)atof(prev + 1);
        *prev = '\0';

        if (line[0] == '\0') continue;

        if (strlen(line) >= MAX_NAME) {
            printf("Skipping saved item: name is too long.\n");
            continue;
        }

        if (count == capacity) resize();

        strcpy(items[count].name, line);
        items[count].price = price;
        items[count].quantity = quantity;

        count++;
    }

    fclose(fp);
}

// ---------- MENU ----------
void menu() {
    printf("\n==============================\n");
    printf(" INVENTORY MANAGEMENT SYSTEM\n");
    printf("==============================\n");
    printf("1. Add Item\n");
    printf("2. View Items\n");
    printf("3. Search Item\n");
    printf("4. Update Item\n");
    printf("5. Delete Item\n");
    printf("6. Total Value\n");
    printf("7. Exit\n");
    printf("==============================\n");
}

// ---------- MAIN ----------
int main() {
    int choice;

    items = malloc(capacity * sizeof(Item));
    if (items == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    load();

    while (1) {
        menu();
        printf("Enter choice: ");

        int status = scanf("%d", &choice);
        if (status == EOF) {
            // input ended (Ctrl+D or pipe closed): stop cleanly
            save();
            free(items);
            printf("\nGoodbye!\n");
            return 0;
        }
        if (status != 1) {
            printf("Invalid input!\n");
            clearInput();
            continue;
        }

        switch (choice) {
            case 1: addItem(); save(); break;
            case 2: viewItems(); break;
            case 3: searchItem(); break;
            case 4: updateItem(); save(); break;
            case 5: deleteItem(); save(); break;
            case 6: totalValue(); break;
            case 7:
                save();
                free(items);
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
