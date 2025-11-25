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