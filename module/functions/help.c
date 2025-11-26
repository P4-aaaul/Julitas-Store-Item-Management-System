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