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