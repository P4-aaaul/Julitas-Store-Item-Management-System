void showHelp() {
    printf("\t===========================================================\n");
    printf("\t|                    HELP INFORMATION                     |\n");
    printf("\t===========================================================\n");
    
    // here you can add more detailed help information
    
    printf("\n\nPress Enter to return to menu...");
    getchar();
    if (getchar() == '\n') showMenu();
}