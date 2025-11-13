// Auto save system
void saveToFile() {
    FILE *file;
    int i;

    file = fopen("../data/inventory.txt", "w");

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

    file = fopen("../data/inventory.txt", "r");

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

    file = fopen("../data/archive.txt", "w");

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

    file = fopen("../data/archive.txt", "r");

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