void showHelp() {
    printf("\n\t\t\t--- HELP INFORMATION ---\n");
    
    // here you can add more detailed help information
    
    printf("\n\nPress Enter to return to menu...");
    getchar();
    if (getchar() == '\n') showMenu();
}