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