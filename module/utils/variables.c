struct Item {
    int id;
    char name[50];
    char category[30];
    int quantity;
    float price;
};

struct Item items[MAX_ITEMS]; 
int totalItems = 0;

struct Item archivedItems[MAX_ITEMS];
int totalArchived = 0;

void showMenu();
void showHelp();
void addItem();
void viewItems();
void searchItem();
void updateItem();
void deleteItem();
void archiveItem();
void recoverItem();
void checkLowStock();
void saveToFile();
void loadFromFile();
void saveArchive();
void loadArchive();