# Retail-Shop-Inventory-and-Billing-System
A C-based retail inventory and billing management system
# Retail Shop Inventory and Billing System

## Project Overview

The **Retail Shop Inventory and Billing System** is a menu-driven application developed using the C programming language. It helps retail shop owners manage product details, monitor stock levels, process customer purchases, generate bills, and analyse sales.

The system reduces manual work and makes inventory and billing operations easier and more efficient.

## Objectives

- To maintain product and stock details.
- To calculate customer bills automatically.
- To generate invoices for purchases.
- To monitor available stock.
- To analyse sales and identify popular products.

## Features

### 1. Product Management

- Add new products.
- Display available products.
- Update product stock.
- Search for products.

### 2. Billing and Invoice Generation

- Enter customer purchase details.
- Calculate the total bill.
- Apply discounts on eligible purchases.
- Calculate tax.
- Generate invoices.

### 3. Low-Stock Warning

Displays a warning when a product's stock falls below the minimum stock level.

### 4. Best-Selling Product Analysis

Identifies the product with the highest sales quantity.

### 5. Daily Sales Summary

Displays the total sales amount and sales details recorded for the current date.

### 6. Unsold Product Tracking

Identifies products that have not been sold.

## Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **IDE:** Visual Studio Code / OnlineGDB
- **Version Control:** Git and GitHub

## C Programming Concepts Used

| Concept         | Application                                   |
| --------------- | --------------------------------------------- |
| Structures      | Store product, customer and bill details      |
| Arrays          | Maintain product and purchase information     |
| Functions       | Divide the program into modules               |
| Pointers        | Access and modify data                        |
| Union           | Store barcode or QR reference information     |
| File Handling   | Store product, sales and invoice records      |
| Storage Classes | Demonstrate auto, static, register and extern |

## Modules

- `addProduct()` – Adds new products to the inventory.
- `displayProducts()` – Displays available products.
- `updateStock()` – Updates product quantities.
- `calculateBill()` – Calculates the purchase amount, discount and tax.
- `generateInvoice()` – Generates the customer's invoice.
- `lowStockWarning()` – Displays products with low stock.
- `bestSellingProduct()` – Identifies the best-selling product.
- `dailySalesSummary()` – Displays daily sales information.
- `unsoldProductTracking()` – Identifies products with no recorded sales.

## Project File Structure

```text
Retail-Shop-Inventory-and-Billing-System/
│
├── main.c
├── README.md
├── products.txt
├── sales.txt
├── invoices.txt
└── screenshots/
```

**Note:** The text files are used to store product, sales and invoice records. If the program creates these files automatically, they do not need to contain data initially.

## How to Run the Project

### Step 1: Clone the Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_LINK
```

### Step 2: Open the Project Folder

Open the downloaded folder in Visual Studio Code or any C-supported IDE.

### Step 3: Compile the Program

Using GCC, execute:

```bash
gcc -std=c99 main.c -o retail
```

### Step 4: Run the Program

**For Windows:**

```bash
retail.exe
```

**For Linux/macOS:**

```bash
./retail
```

## Sample Screenshots

Add screenshots of the program outputs in the `screenshots` folder.

Include screenshots of:

- Main menu
- Product details
- Low-stock warning
- Customer billing and invoice
- Best-selling product analysis
- Daily sales summary
- Unsold product tracking

## Team Members

| Name     | Role           |
| -------- | -------------- |
| Harini Suresh Kumar | Product and inventory management |
| Maya Manasika | Customer and shopping cart management |
| Dhayalini | Billing and tax calculation |
| Varnika Shree | Invoice generation and sales reports |


## Future Enhancements

- Add a graphical user interface.
- Introduce barcode scanning.
- Generate printable invoices.
- Add password-based administrator login.
- Store records using a database.

## Conclusion

The Retail Shop Inventory and Billing System provides a simple and efficient way to manage retail shop operations. It demonstrates the practical application of C programming concepts such as structures, arrays, pointers, functions, unions and file handling.

The additional features, including low-stock warnings, best-selling product analysis, daily sales summaries and unsold product tracking, make the system more useful for inventory and sales management.

