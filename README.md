# Shop Inventory & Point of Sale (POS) System (C)

A console-based retail inventory management and multi-item Point of Sale (POS) checkout system written in C using custom structs and binary file persistence.

## Features
- **Inventory Management:** Add products with auto-incrementing IDs, search by product name, restock items, and calculate total stock valuation.
- **Low-Stock Monitoring:** Automatically flags products with 5 or fewer units remaining (`LOW STOCK!`) or 0 units (`OUT OF STOCK`).
- **Multi-Item POS Checkout:** Supports adding multiple items into a customer cart, validates available stock, prints itemized receipts, and deducts inventory automatically.
- **Binary File Persistence:** Stores and loads `Product` records directly in `inventory.dat` using `fopen`, `fwrite`, and `fread`.
- **Input Buffer Protection:** Safely clears leftover newline characters (`clearInputBuffer()`) to prevent infinite input loops.

## How to Run
1. Open `main.c` in **Embarcadero Dev-C++** (or compile via terminal: `gcc main.c -o ShopPOS`).
2. Press **F11** (Compile & Run).



