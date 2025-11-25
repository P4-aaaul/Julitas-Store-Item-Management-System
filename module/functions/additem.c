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
    
    // Warning for low stock
    if (newItem.quantity < 5) {
        printf("WARNING: Low stock item!\n");
    }
}