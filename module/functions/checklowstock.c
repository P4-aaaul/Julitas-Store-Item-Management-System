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