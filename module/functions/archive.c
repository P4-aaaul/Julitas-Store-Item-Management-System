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
