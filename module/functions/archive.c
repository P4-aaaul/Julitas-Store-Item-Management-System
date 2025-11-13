void archiveItem() {
    int id;
    int i, j;
    int found = 0;
    char confirm;
    
    printf("\n--- ARCHIVE ITEM ---\n");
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
                // Add to archive array
                archivedItems[totalArchived] = items[i];
                totalArchived++;
                
                // Remove from active inventory
                for (j = i; j < totalItems - 1; j++) {
                    items[j] = items[j + 1];
                }
                totalItems--;
                
                printf("\nItem archived successfully!\n");
                
                // Save both files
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
    
    // Display archived items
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
    
    // Check if inventory has space
    if (totalItems >= MAX_ITEMS) {
        printf("\nError: Active inventory is full! Cannot recover item.\n");
        printf("Please archive some items first.\n");
        printf("\n\nPress Enter to return to menu...");
        getchar();
        if (getchar() == '\n') showMenu();
        return;
    }
    
    // Find item in archive
    for (i = 0; i < totalArchived; i++) {
        if (archivedItems[i].id == id) {
            found = 1;
            
            printf("\nRecovering item:\n");
            printf("Name: %s\n", archivedItems[i].name);
            printf("Category: %s\n", archivedItems[i].category);
            printf("Quantity: %d\n", archivedItems[i].quantity);
            printf("Price: %.2f\n", archivedItems[i].price);
            
            // Move to active inventory
            items[totalItems] = archivedItems[i];
            totalItems++;
            
            // Remove from archive
            for (j = i; j < totalArchived - 1; j++) {
                archivedItems[j] = archivedItems[j + 1];
            }
            totalArchived--;
            
            printf("\nItem recovered successfully!\n");
            
            // Save both files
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
