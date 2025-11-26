/*
░█████╗░░█████╗░██████╗░███████╗  ███╗░░░███╗░█████╗░███╗░░██╗██╗░░██╗███████╗██╗░░░██╗░██████╗
██╔══██╗██╔══██╗██╔══██╗██╔════╝  ████╗░████║██╔══██╗████╗░██║██║░██╔╝██╔════╝╚██╗░██╔╝██╔════╝
██║░░╚═╝██║░░██║██║░░██║█████╗░░  ██╔████╔██║██║░░██║██╔██╗██║█████═╝░█████╗░░░╚████╔╝░╚█████╗░
██║░░██╗██║░░██║██║░░██║██╔══╝░░  ██║╚██╔╝██║██║░░██║██║╚████║██╔═██╗░██╔══╝░░░░╚██╔╝░░░╚═══██╗
╚█████╔╝╚█████╔╝██████╔╝███████╗  ██║░╚═╝░██║╚█████╔╝██║░╚███║██║░╚██╗███████╗░░░██║░░░██████╔╝
░╚════╝░░╚════╝░╚═════╝░╚══════╝  ╚═╝░░░░░╚═╝░╚════╝░╚═╝░░╚══╝╚═╝░░╚═╝╚══════╝░░░╚═╝░░░╚═════╝░

BACKUP VERSION - ALL CODE IN ONE FILE FOR TESTING
*/

#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 50

// ============================================================================
// STRUCTURES AND GLOBAL VARIABLES
// ============================================================================

struct Item {
    int id;
    char name[50];
    char category[30];
    int quantity;
    float price;
};

struct Item items[MAX_ITEMS]; 
int totalItems = 0;

struct Item archivedItems[MAX_ITEMS];
int totalArchived = 0;

// Function prototypes
void showMenu();
void addItem();
void viewItems();
void searchItem();
void updateItem();
void deleteItem();
void archiveItem();
void recoverItem();
void checkLowStock();
void saveToFile();
void loadFromFile();
void saveArchive();
void loadArchive();
void showHelp();

// ============================================================================
// DATABASE FUNCTIONS
// ============================================================================

void saveToFile() {
    FILE *file;
    int i;

    file = fopen("data/inventory.txt", "w");

    if (file == NULL) {
        printf("Error saving to file!\n");
        return;
    }
    
    for (i = 0; i < totalItems; i++) {
        fprintf(file, "%d|%s|%s|%d|%.2f\n",
                items[i].id,
                items[i].name,
                items[i].category,
                items[i].quantity,
                items[i].price);
    }
    
    fclose(file);
    printf("Data saved to file!\n");
}

void loadFromFile() {
    FILE *file;
    int count = 0;

    file = fopen("data/inventory.txt", "r");

    if (file == NULL) {
        printf("No saved data found. Starting fresh.\n");
        return;
    }
    
    while (count < MAX_ITEMS) {
        int result = fscanf(file, "%d|%[^|]|%[^|]|%d|%f\n",
                           &items[count].id,
                           items[count].name,
                           items[count].category,
                           &items[count].quantity,
                           &items[count].price);
        
        if (result == 5) {
            count++;
        } else {
            break;
        }
    }
    
    fclose(file);
    totalItems = count;
    printf("Loaded %d items from file.\n", totalItems);
}

void saveArchive() {
    FILE *file;
    int i;

    file = fopen("data/archive.txt", "w");

    if (file == NULL) {
        printf("Error saving to archive file!\n");
        return;
    }
    
    for (i = 0; i < totalArchived; i++) {
        fprintf(file, "%d|%s|%s|%d|%.2f\n",
                archivedItems[i].id,
                archivedItems[i].name,
                archivedItems[i].category,
                archivedItems[i].quantity,
                archivedItems[i].price);
    }
    
    fclose(file);
    printf("Archive data saved to file!\n");
}

void loadArchive() {
    FILE *file;
    int count = 0;

    file = fopen("data/archive.txt", "r");

    if (file == NULL) {
        printf("No archived data found.\n");
        return;
    }
    
    while (count < MAX_ITEMS) {
        int result = fscanf(file, "%d|%[^|]|%[^|]|%d|%f\n",
                           &archivedItems[count].id,
                           archivedItems[count].name,
                           archivedItems[count].category,
                           &archivedItems[count].quantity,
                           &archivedItems[count].price);
        
        if (result == 5) {
            count++;
        } else {
            break;
        }
    }
    
    fclose(file);
    totalArchived = count;
    printf("Loaded %d archived items from file.\n", totalArchived);
}

// ============================================================================
// ADD ITEM FUNCTION
// ============================================================================

void addItem() {
    int i;
    
    //printf("\n--- ADD NEW ITEM ---\n");
    printf("\t===========================================================\n");
    printf("\t|                    ADD NEW ITEM                         |\n");
    printf("\t===========================================================\n");
    printf("------------------------------------------------------------------\n\n");
    
    if (totalItems >= MAX_ITEMS) {
        printf("Sorry, inventory is full!\n");
        return;
    }
    
    struct Item newItem;
    
    newItem.id = totalItems + 1;
    printf("Item ID: %d\n", newItem.id);
    
    printf("Enter item name: ");
    scanf(" %[^\n]", newItem.name);
    
    for (i = 0; i < totalItems; i++) {
        if (strcmp(items[i].name, newItem.name) == 0) {
            printf("Error: Item already exists!\n");
            return addItem();
        }
    }
    
    printf("Enter category: ");
    scanf(" %[^\n]", newItem.category);
    
    printf("Enter quantity: ");
    scanf("%d", &newItem.quantity);
    
    if (newItem.quantity <= 0) {
        printf("Error: Quantity must be positive!\n");
        return addItem();
    }
    
    printf("Enter price: ");
    scanf("%f", &newItem.price);
    
    if (newItem.price <= 0) {
        printf("Error: Price must be positive!\n");
        return addItem();
    }
    
    items[totalItems] = newItem;
    totalItems++;
    
    printf("\nItem added successfully!\n");
    printf("------------------------------------------------------------------\n\n");
    
    // Auto-save to file
    saveToFile();
    showMenu();
    
    if (newItem.quantity < 5) {
        printf("WARNING: Low stock item!\n");
    }
}

// ============================================================================
// VIEW ITEMS FUNCTION
// ============================================================================

void viewItems() {
    int i;
    
    printf("\t===========================================================\n");
    printf("\t|                    INVENTORY LIST                       |\n");
    printf("\t===========================================================\n");
    
    if (totalItems == 0) {
        printf("No items in inventory.\n");
        return;
    }

    printf("--------------------------------------------------------------------------------------------------\n");
    printf("|%-5s | %-35s | %-20s | %-10s | %-10s\t |\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("--------------------------------------------------------------------------------------------------\n");
    
    for (i = 0; i < totalItems; i++) {
        printf("|%-5d | %-35s | %-20s | %-10d | P%-9.2f\t |", 
               items[i].id,
               items[i].name,
               items[i].category,
               items[i].quantity,
               items[i].price);
        
        if (items[i].quantity < 5) {
            printf(" *LOW*");
        }
        printf("\n");
        printf("--------------------------------------------------------------------------------------------------\n");
    }
    printf("\nTotal items: %d\n", totalItems);
    printf("\n\nPress Enter to return to menu...");
    getchar();
    if (getchar() == '\n') showMenu();
}

// ============================================================================
// SEARCH ITEM FUNCTION
// ============================================================================

void searchItem() {
    char searchName[50];
    int i;
    int found = 0;
    
    printf("\t===========================================================\n");
    printf("\t|                     SEARCH ITEM                         |\n");
    printf("\t===========================================================\n");
    printf("Enter item name to search: ");
    scanf(" %[^\n]", searchName);
    
    printf("\n%-5s %-20s %-15s %-10s %-10s\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("------------------------------------------------------------------\n");
    
    for (i = 0; i < totalItems; i++) {
        if (strstr(items[i].name, searchName) != NULL) {
            printf("%-5d %-20s %-15s %-10d P%-9.2f\n", 
                   items[i].id,
                   items[i].name,
                   items[i].category,
                   items[i].quantity,
                   items[i].price);
            found = 1;
            printf("\n\nPress Enter to return to menu...");
            getchar();
            if (getchar() == '\n') showMenu();
        }
    }
    
    if (found == 0) {
        printf("No items found.\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

// ============================================================================
// UPDATE ITEM FUNCTION
// ============================================================================

void updateItem() {
    int id;
    int i;
    int found = 0;
    int choice;
    
    printf("\t===========================================================\n");
    printf("\t|                     UPDATE ITEM                         |\n");
    printf("\t===========================================================\n");
    printf("Enter item ID to update: ");
    scanf("%d", &id);
    
    for (i = 0; i < totalItems; i++) {
        if (items[i].id == id) {
            found = 1;
            
            printf("\nCurrent details:\n");
            printf("Name: %s\n", items[i].name);
            printf("Category: %s\n", items[i].category);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            
            printf("\nWhat to update?\n");
            printf("1. Quantity\n");
            printf("2. Price\n");
            printf("3. Both\n");
            printf("Choice: ");
            scanf("%d", &choice);
            
            if (choice == 1 || choice == 3) {
                printf("Enter new quantity: ");
                scanf("%d", &items[i].quantity);
            }
            
            if (choice == 2 || choice == 3) {
                printf("Enter new price: ");
                scanf("%f", &items[i].price);
            }
            
            printf("\nItem updated successfully!\n");
            
            saveToFile();

            printf("\n\nPress Enter to return to menu...");
            getchar();
            if (getchar() == '\n') showMenu();
            break;
        }
    }
    
    if (found == 0) {
        printf("Item not found!\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

// ============================================================================
// DELETE ITEM FUNCTION
// ============================================================================

void deleteItem() {
    int id;
    int i, j;
    int found = 0;
    char confirm;
    
    printf("\t===========================================================\n");
    printf("\t|                     DELETE ITEM                         |\n");
    printf("\t===========================================================\n");
    printf("Enter item ID to delete: ");
    scanf("%d", &id);
    
    for (i = 0; i < totalItems; i++) {
        if (items[i].id == id) {
            found = 1;
            
            printf("\nItem to delete:\n");
            printf("Name: %s\n", items[i].name);
            printf("Category: %s\n", items[i].category);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            
            printf("\nAre you sure? (y/n): ");
            scanf(" %c", &confirm);
            
            if (confirm == 'y' || confirm == 'Y') {
                for (j = i; j < totalItems - 1; j++) {
                    items[j] = items[j + 1];
                }
                totalItems--;
                printf("\nItem deleted successfully!\n");
                
                saveToFile();
                printf("\n\nPress Enter to return to menu...");
                getchar();
                if (getchar() == '\n') showMenu();
            } else {
                printf("\nDeletion cancelled.\n");
            }
            break;
        }
    }
    
    if (found == 0) {
        printf("Item not found!\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

// ============================================================================
// ARCHIVE FUNCTIONS
// ============================================================================

void archiveItem() {
    int id;
    int i, j;
    int found = 0;
    char confirm;
    
    printf("\t===========================================================\n");
    printf("\t|                    ARCHIVE ITEM                         |\n");
    printf("\t===========================================================\n");
    printf("Enter item ID to archive: ");
    scanf("%d", &id);
    
    for (i = 0; i < totalItems; i++) {
        if (items[i].id == id) {
            found = 1;
            
            printf("\nItem to archive:\n");
            printf("Name: %s\n", items[i].name);
            printf("Category: %s\n", items[i].category);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            
            printf("\nAre you sure you want to archive this item? (y/n): ");
            scanf(" %c", &confirm);
            
            if (confirm == 'y' || confirm == 'Y') {
                archivedItems[totalArchived] = items[i];
                totalArchived++;
                
                for (j = i; j < totalItems - 1; j++) {
                    items[j] = items[j + 1];
                }
                totalItems--;
                
                printf("\nItem archived successfully!\n");
                
                saveToFile();
                saveArchive();
                
                printf("\n\nPress Enter to return to menu...");
                getchar();
                if (getchar() == '\n') showMenu();
            } else {
                printf("\nArchive cancelled.\n");
                printf("\n\nPress Enter to return to menu...");
                getchar();
                if (getchar() == '\n') showMenu();
            }
            break;
        }
    }
    
    if (found == 0) {
        printf("Item not found in active inventory!\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

void recoverItem() {
    int id;
    int i, j;
    int found = 0;
    
    printf("\n--- RECOVER ARCHIVED ITEM ---\n");
    
    if (totalArchived == 0) {
        printf("No archived items found.\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
        return;
    }
    
    printf("\nArchived Items:\n");
    printf("--------------------------------------------------------------------------\n");
    printf("|%-5s | %-20s | %-15s | %-10s | %-10s|\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("--------------------------------------------------------------------------\n");
    
    for (i = 0; i < totalArchived; i++) {
        printf("|%-5d | %-20s | %-15s | %-10d | P%-9.2f|\n", 
               archivedItems[i].id,
               archivedItems[i].name,
               archivedItems[i].category,
               archivedItems[i].quantity,
               archivedItems[i].price);
        printf("--------------------------------------------------------------------------\n");
    }
    
    printf("\nEnter item ID to recover: ");
    scanf("%d", &id);
    
    if (totalItems >= MAX_ITEMS) {
        printf("\nError: Active inventory is full! Cannot recover item.\n");
        printf("Please archive some items first.\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
        return;
    }
    
    for (i = 0; i < totalArchived; i++) {
        if (archivedItems[i].id == id) {
            found = 1;
            
            printf("\nRecovering item:\n");
            printf("Name: %s\n", archivedItems[i].name);
            printf("Category: %s\n", archivedItems[i].category);
            printf("Quantity: %d\n", archivedItems[i].quantity);
            printf("Price: %.2f\n", archivedItems[i].price);
            
            // Find correct position to keep ID based on ID
            int insertPos = totalItems;
            for (j = 0; j < totalItems; j++) {
                if (items[j].id > archivedItems[i].id) {
                    insertPos = j;
                    break;
                }
            }
            
            // Shift items to make space for recovered item
            for (j = totalItems; j > insertPos; j--) {
                items[j] = items[j - 1];
            }
            
            // Insert recovered item in correct position
            items[insertPos] = archivedItems[i];
            totalItems++;
            
            // Remove from archive
            for (j = i; j < totalArchived - 1; j++) {
                archivedItems[j] = archivedItems[j + 1];
            }
            totalArchived--;
            
            printf("\nItem recovered successfully and sorted by ID!\n");
            
            saveToFile();
            saveArchive();
            
            printf("\n\nPress Enter to return to menu...");
            getchar();
            if (getchar() == '\n') showMenu();
            break;
        }
    }
    
    if (found == 0) {
        printf("Item not found in archive!\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

// ============================================================================
// CHECK LOW STOCK FUNCTION
// ============================================================================

void checkLowStock() {
    int i;
    int count = 0;
    
    printf("\t===========================================================\n");
    printf("\t|                     LOW STOCK ALERT                     |\n");
    printf("\t===========================================================\n");
    printf("\nItems with less than 5 units:\n\n");
    
    printf("--------------------------------------------------------------------------\n");
    printf("|%-5s | %-20s | %-15s | %-10s | %-10s|\n", "ID", "Name", "Category", "Quantity", "Price");
    printf("--------------------------------------------------------------------------\n");
    
    for (i = 0; i < totalItems; i++) {
        if (items[i].quantity < 5) {
            printf("|%-5d | %-20s | %-15s | %-10d | P%-9.2f|\n", 
                   items[i].id,
                   items[i].name,
                   items[i].category,
                   items[i].quantity,
                   items[i].price);
            count++;
            printf("--------------------------------------------------------------------------\n");
        }
    }
    
    if (count == 0) {
        printf("All items are well stocked!\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    } else {
        printf("\nTotal low stock items: %d\n", count);
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
    }
}

// ============================================================================
// HELP FUNCTION
// ============================================================================

void showHelp() {
    printf("\t===========================================================\n");
    printf("\t|                    HELP INFORMATION                     |\n");
    printf("\t===========================================================\n");
    
    printf("\n  WELCOME TO JULITA'S STORE INVENTORY MANAGEMENT SYSTEM\n");
    printf("  ======================================================\n\n");
    
    printf("  This system helps you manage your store inventory efficiently.\n");
    printf("  Below is a guide to help you navigate through the features:\n\n");
    
    printf("  1. ADD ITEM\n");
    printf("     - Use this to add new products to your inventory\n");
    printf("     - You'll need to provide: Name, Category, Quantity, and Price\n");
    printf("     - The system automatically generates a sorted Item ID for each product\n\n");
    
    printf("  2. VIEW ITEMS\n");
    printf("     - Displays all items currently in your inventory\n");
    printf("     - Shows a formatted table with all product details\n");
    printf("     - Great for getting an overview of your stock\n\n");
    
    printf("  3. UPDATE ITEM\n");
    printf("     - Modify existing item information\n");
    printf("     - You can update name, category, quantity, or price\n");
    printf("     - Useful for price changes or restocking updates\n\n");
    
    printf("  4. DELETE ITEM\n");
    printf("     - Permanently removes an item from your inventory\n");
    printf("     - You'll be asked to confirm before deletion\n");
    printf("     - Use with caution as this action cannot be undone\n\n");
    
    printf("  5. SEARCH ITEM\n");
    printf("     - Quickly find items by ID, name, or category\n");
    printf("     - Helpful when you have many items in inventory\n");
    printf("     - Supports partial name matching\n\n");
    
    printf("  6. CHECK LOW STOCK\n");
    printf("     - Identifies items that are running low in quantity\n");
    printf("     - Helps you know what to reorder\n");
    printf("     - Keeps your inventory well-stocked\n\n");
    
    printf("  7. ARCHIVE ITEM\n");
    printf("     - Move items to archive instead of deleting them\n");
    printf("     - Useful for seasonal items or discontinued products\n");
    printf("     - Archived items can be recovered later if needed\n\n");
    
    printf("  8. RECOVER ITEM\n");
    printf("     - Restore archived items back to active inventory\n");
    printf("     - Items are automatically sorted by ID when recovered\n");
    printf("     - View all archived items before choosing which to recover\n\n");
    
    printf("  TIPS FOR BEST USE:\n");
    printf("  - Regularly check low stock to avoid running out of products\n");
    printf("  - Use archive feature instead of delete to keep historical data\n");
    printf("  - Keep Item IDs organized and sequential for easier management\n");
    printf("  - Update quantities promptly after sales or restocking\n");
    printf("  - Use clear, descriptive names and categories for easy searching\n\n");
    
    printf("\n\nPress Enter to return to menu...");
    getchar();
    if (getchar() == '\n') showMenu();
}

// ============================================================================
// MENU FUNCTION
// ============================================================================

void showMenu() {
    int choice;
    
    printf("\t===========================================================\n");
    printf("\n\t           Julitas Store Item Management System          \n\n");
    printf("\t===========================================================\n\n");
    printf("\t\t     ===  ======  ===  ===    ===  ======                  \n");
    printf("\t\t     ===  ==      ===  ====  ====  ==                      \n");
    printf("\t\t     ===  ======  ===  == ==== ==  ======                  \n");
    printf("\t\t     ===      ==  ===  ==  ==  ==      ==                  \n");
    printf("\t\t   =====  ======  ===  ==      ==  ======                  \n");
    printf("\n\t===========================================================\n\n");
    printf("\t\tControl Panel\n");
    printf("\t[1] Add Item\t\t-Add a new item to the inventory\n");
    printf("\t[2] View All Items\t-View all items in the inventory\n");
    printf("\t[3] Search Item\t\t-Search for an item by name or ID\n");
    printf("\t[4] Update Item\t\t-Update details of an existing item\n");
    printf("\t[5] Archive Item\t-Archive an item from the inventory\n");
    printf("\t[6] Recover Item\t-Recover an archived item\n");
    printf("\t[7] Low Stock Alert\t-Check for low stock items\n");
    printf("\n\t-----------------------------------------------------------\n\n");
    printf("\t[8] Help\t\t-Show help information\n");
    printf("\t[0] Exit\t\t-Exit the application\n");
    printf("\n\t===========================================================\n");
    printf("\n\tPlease select an option using your keyboard [0-8] : ");
    scanf("%d", &choice);

    switch (choice) {
        case 0:
            printf("\nSaving data before exit...\n");
            saveToFile();
            saveArchive();
            printf("\nThank you for using the system!\n");
            printf("CODE MONKEYS (Group 3)\n\n");
            return;
        case 1:
            addItem();
            break;
        case 2:
            viewItems();
            break;
        case 3:
            searchItem();
            break;
        case 4:
            updateItem();
            break;
        case 5:
            archiveItem();
            break;
        case 6:
            recoverItem();
            break;
        case 7:
            checkLowStock();
            break;
        case 8:
            showHelp();
            break;
        default:
            printf("\nInvalid choice! Please try again.\n");
            printf("\n\nPress Enter to return to menu...");
            getchar();
            if (getchar() == '\n') showMenu();
            break;
    }
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================

int main() {    
    // auto sync ang data pag open sa program
    loadFromFile();
    loadArchive();
    
    // Main menu
    showMenu();
    return 0;
}
