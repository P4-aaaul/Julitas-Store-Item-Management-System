# 🛒 Julitas Store Item Management System (JSIMS)

![C](https://img.shields.io/badge/Language-C-blue.svg)
![Status](https://img.shields.io/badge/Status-Active-success.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A comprehensive inventory management system built in C for managing store items with features like add, view, search, update, archive, and recovery functionality.

---

## 📋 Table of Contents
- [Features](#-features)
- [System Requirements](#-system-requirements)
- [Installation](#-installation)
- [Usage](#-usage)
- [File Structure](#-file-structure)
- [Data Format](#-data-format)
- [Program Flow](#-program-flow)
- [Screenshots](#-screenshots)
- [Contributing](#-contributing)
- [Credits](#-credits)

---

## ✨ Features

### Core Functionality
- ✅ **Add Item** - Add new items to inventory with validation
- 📊 **View All Items** - Display complete inventory with low stock alerts
- 🔍 **Search Item** - Find items by name with partial matching
- ✏️ **Update Item** - Modify quantity and price of existing items
- 📦 **Archive Item** - Move items to archive instead of permanent deletion
- ♻️ **Recover Item** - Restore archived items back to active inventory
- ⚠️ **Low Stock Alert** - Identify items with quantity less than 5
- 💾 **Auto-Save** - Automatic file saving after every data modification

### Advanced Features
- **Dual-File System** - Separate files for active inventory and archived items
- **Data Persistence** - Load data automatically on program start
- **Input Validation** - Prevent duplicate entries and invalid data
- **Capacity Management** - Maximum 50 items in active inventory
- **Confirmation Prompts** - Require user confirmation for critical operations

---

## 💻 System Requirements

- **Compiler**: GCC (TDM-GCC or MinGW recommended for Windows)
- **C Standard**: C99 or later
- **Operating System**: Windows, Linux, or macOS
- **Memory**: Minimal (< 1 MB)
- **Storage**: ~10 KB for program + data files

---

## 🚀 Installation

### Windows (TDM-GCC)

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/item-management-system.git
   cd "Item Management System (Final Project)"
   ```

2. **Compile the program**
   ```bash
   gcc -Wall -Wextra -g main.c -o output/main.exe
   ```

3. **Run the program**
   ```bash
   cd output
   main.exe
   ```

### Linux/macOS

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/item-management-system.git
   cd "Item Management System (Final Project)"
   ```

2. **Compile the program**
   ```bash
   gcc -Wall -Wextra -g main.c -o output/main
   ```

3. **Run the program**
   ```bash
   cd output
   ./main
   ```

---

## 📖 Usage

### Main Menu Options

```
╔═══════════════════════════════════════════════════════════╗
║         Julitas Store Item Management System              ║
╚═══════════════════════════════════════════════════════════╝

        Control Panel
    [1] Add Item        - Add a new item to the inventory
    [2] View All Items  - View all items in the inventory
    [3] Search Item     - Search for an item by name or ID
    [4] Update Item     - Update details of an existing item
    [5] Archive Item    - Archive an item from the inventory
    [6] Recover Item    - Recover an archived item
    [7] Low Stock Alert - Check for low stock items
    -----------------------------------------------------------
    [8] Help            - Show help information
    [0] Exit            - Exit the application
```

### Example Workflow

#### Adding an Item
```
1. Select option [1]
2. Enter item name: "Coca Cola"
3. Enter category: "Beverages"
4. Enter quantity: 20
5. Enter price: 20.00
6. Item saved automatically
```

#### Archiving an Item
```
1. Select option [5]
2. Enter item ID to archive: 7
3. View item details
4. Confirm archive (y/n): y
5. Item moved to archive.txt
```

#### Recovering an Item
```
1. Select option [6]
2. View list of archived items
3. Enter item ID to recover: 7
4. Item restored to active inventory
```

---

## 📁 File Structure

```
Item Management System (Final Project)/
│
├── main.c                          # Main program entry point
├── README.md                       # This file
├── run_simple.bat                  # Quick run script (Windows)
│
├── data/
│   ├── inventory.txt              # Active inventory data
│   └── archive.txt                # Archived items data
│
├── module/
│   ├── modules.c                  # Module aggregator
│   │
│   ├── utils/
│   │   └── variables.c            # Global variables and structures
│   │
│   └── functions/
│       ├── menu.c                 # Main menu interface
│       ├── additem.c              # Add item functionality
│       ├── viewitems.c            # View all items
│       ├── searchitem.c           # Search functionality
│       ├── updateitem.c           # Update item details
│       ├── archive.c              # Archive & recover functions
│       ├── checklowstock.c        # Low stock alert
│       ├── database.c             # File I/O operations
│       └── help.c                 # Help information
│
└── output/
    └── main.exe                   # Compiled executable
```

---

## 📊 Data Format

Both `inventory.txt` and `archive.txt` use a pipe-delimited format:

```
id|name|category|quantity|price
```

### Example Data
```
1|Coca Cola|Beverages|20|20.00
2|Lucky Me|Noodles|15|12.50
3|Piattos|Snacks|10|15.00
4|Century Tuna|Canned Goods|4|35.00
5|Royal|Beverages|25|20.00
```

### Field Specifications
- **ID**: Integer (auto-generated, unique)
- **Name**: String (max 50 characters)
- **Category**: String (max 30 characters)
- **Quantity**: Integer (must be > 0)
- **Price**: Float (2 decimal places, must be > 0)

---

## 🔄 Program Flow

```mermaid
flowchart TD
    Start([Start]) --> LoadInv[Load inventory.txt]
    LoadInv --> LoadArch[Load archive.txt]
    LoadArch --> Menu[Main Menu]
    
    Menu --> Choice{Select Option}
    
    Choice -->|1| Add[Add Item]
    Choice -->|2| View[View Items]
    Choice -->|3| Search[Search Item]
    Choice -->|4| Update[Update Item]
    Choice -->|5| Archive[Archive Item]
    Choice -->|6| Recover[Recover Item]
    Choice -->|7| Low[Low Stock Alert]
    Choice -->|8| Help[Help]
    Choice -->|0| Exit[Exit & Save]
    
    Add --> Menu
    View --> Menu
    Search --> Menu
    Update --> Menu
    Archive --> SaveBoth1[Save Both Files] --> Menu
    Recover --> SaveBoth2[Save Both Files] --> Menu
    Low --> Menu
    Help --> Menu
    
    Exit --> SaveFiles[Save inventory.txt & archive.txt]
    SaveFiles --> End([End])
    
    style Start fill:#8F00FF
    style End fill:#00008B
    style Menu fill:#BA8E23
```

For the complete detailed flowchart, see [FLOWCHART.md](FLOWCHART.md)

---

## 📸 Screenshots

### Main Menu
```
    ===========================================================

               Julitas Store Item Management System          

    ===========================================================

             ===  ======  ===  ===    ===  ======                  
             ===  ==      ===  ====  ====  ==                      
             ===  ======  ===  == ==== ==  ======                  
             ===      ==  ===  ==  ==  ==      ==                  
           =====  ======  ===  ==      ==  ======                  

    ===========================================================
```

### Inventory Display
```
--------------------------------------------------------------------------
|ID    | Name                 | Category        | Quantity   | Price      |
--------------------------------------------------------------------------
|1     | Coca Cola            | Beverages       | 20         | P20.00     |
|2     | Lucky Me             | Noodles         | 15         | P12.50     |
|3     | Piattos              | Snacks          | 10         | P15.00     |
|4     | Century Tuna         | Canned Goods    | 4          | P35.00     | *LOW*
--------------------------------------------------------------------------
```

---

## 🤝 Contributing

Contributions are welcome! Please follow these steps:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Coding Standards
- Use consistent indentation (4 spaces)
- Add comments for complex logic
- Follow existing naming conventions
- Test all changes before submitting

---

## 👥 Credits

**CODE MONKEYS (Group 3)**

Developed as a final project for [Your Course Name]

### Team Members
- [Team Member 1] - Lead Developer
- [Team Member 2] - Database Design
- [Team Member 3] - UI/UX Design
- [Team Member 4] - Testing & Documentation

### Acknowledgments
- Instructor: [Instructor Name]
- Institution: [Your Institution]
- Course: [Course Code/Name]
- Academic Year: 2025

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## 📞 Contact

For questions or support, please contact:
- Email: your.email@example.com
- GitHub: [@yourusername](https://github.com/yourusername)

---

## 🔮 Future Enhancements

- [ ] Add database integration (SQLite)
- [ ] Implement category-based filtering
- [ ] Add sales/transaction tracking
- [ ] Generate PDF/Excel reports
- [ ] Multi-user support with authentication
- [ ] Web-based interface
- [ ] Barcode scanning support
- [ ] Real-time inventory alerts

---

**⭐ If you find this project helpful, please give it a star!**

---

*Last Updated: November 13, 2025*
