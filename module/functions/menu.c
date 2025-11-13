void showMenu()
{
    int choice;
    
    printf("\t===========================================================\n");
    printf("\n\t           Julitas Store Item Management System          \n\n");
    printf("\t===========================================================\n\n");
    printf("\t\t     ===  ======  ===  ===    ===  ======                  \n");
    printf("\t\t     ===  ==      ===  ====  ====  ==                      \n");
    printf("\t\t     ===  ======  ===  == ==== ==  ======                  \n");
    printf("\t\t     ===      ==  ===  ==  ==  ==      ==                  \n");
    printf("\t\t   =====  ======  ===  ==      ==  ======                  \n");
    printf("\n\t===========================================================\n\n");
    printf("\t\tControl Panel\n");
    printf("\t[1] Add Item\t\t-Add a new item to the inventory\n");
    printf("\t[2] View All Items\t-View all items in the inventory\n");
    printf("\t[3] Search Item\t\t-Search for an item by name or ID\n");
    printf("\t[4] Update Item\t\t-Update details of an existing item\n");
    printf("\t[5] Archive Item\t-Archive an item from the inventory\n");
    printf("\t[6] Recover Item\t-Recover an archived item\n");
    printf("\t[7] Low Stock Alert\t-Check for low stock items\n");
    printf("\n\t-----------------------------------------------------------\n\n");
    printf("\t[8] Help\t\t-Show help information\n");
    printf("\t[0] Exit\t\t-Exit the application\n");
    printf("\n\t===========================================================\n");
    printf("\n\tPlease select an option using your keyboard [0-8] : ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 0:
            printf("\nSaving data before exit...\n");
            saveToFile();
            saveArchive();
            printf("\nThank you for using the system!\n");
            printf("CODE MONKEYS (Group 3)\n\n");
            return;  // Exit the function and program
        case 1:
            addItem();
            break;
        case 2:
            viewItems();
            break;
        case 3:
            searchItem();
            break;
        case 4:
            updateItem();
            break;
        case 5:
            archiveItem();
            break;
        case 6:
            recoverItem();
            break;
        case 7:
            checkLowStock();
            break;
        case 8:
            //showHelp();
            break;
        default:
            printf("\nInvalid choice! Please try again.\n");
            printf("\n\nPress Enter to return to menu...");
            getchar();
            if (getchar() == '\n') showMenu();
            break;
    }
}