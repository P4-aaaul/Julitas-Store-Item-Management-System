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