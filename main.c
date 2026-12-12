
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100
#define LOW_STOCK 5

/* Extern storage class */
float taxRate = 0.05;

/* Product structure */
struct Product
{
    int id;
    char name[30];
    float price;
    int quantity;
    int sold;

    /* Union for barcode or QR reference */
    union ProductCode
    {
        long barcode;
        char qr[30];
    } code;

    int codeType;
};

/* Customer structure */
struct Customer
{
    char name[30];
    char phone[15];
};

/* Bill structure */
struct Bill
{
    float subtotal;
    float discount;
    float tax;
    float total;
};

/* Function declarations */
void getDate(char date[]);
void loadProducts(struct Product p[], int *n);
void saveProducts(struct Product p[], int n);
void addProduct(struct Product p[], int *n);
void displayProducts(struct Product p[], int n);
void updateStock(struct Product p[], int n);
int searchProduct(struct Product p[], int n, int id);
float calculateBill(float subtotal, struct Bill *b);

void generateInvoice(struct Customer c, struct Bill b,
                     int cartIndex[], int cartQty[],
                     int count, struct Product p[]);

void purchase(struct Product p[], int n);
void lowStockWarning(struct Product p[], int n);
void bestSellingAnalysis(struct Product p[], int n);
void dailySalesSummary(void);
void unsoldProductTracking(struct Product p[], int n);

/* Get current date */
void getDate(char date[])
{
    time_t t;
    struct tm *tmInfo;

    t = time(NULL);
    tmInfo = localtime(&t);

    strftime(date, 20, "%d-%m-%Y", tmInfo);
}

/* Load products from file */
void loadProducts(struct Product p[], int *n)
{
    FILE *fp;

    *n = 0;
    fp = fopen("products.txt", "r");

    if(fp == NULL)
        return;

    while(*n < MAX &&
          fscanf(fp, "%d %29s %f %d %d %d",
                 &p[*n].id,
                 p[*n].name,
                 &p[*n].price,
                 &p[*n].quantity,
                 &p[*n].sold,
                 &p[*n].codeType) == 6)
    {
        if(p[*n].codeType == 1)
        {
            if(fscanf(fp, "%ld",
                      &p[*n].code.barcode) != 1)
                break;
        }
        else
        {
            if(fscanf(fp, "%29s",
                      p[*n].code.qr) != 1)
                break;
        }

        (*n)++;
    }

    fclose(fp);
}

/* Save products to file */
void saveProducts(struct Product p[], int n)
{
    FILE *fp;
    int i;

    fp = fopen("products.txt", "w");

    if(fp == NULL)
    {
        printf("Unable to save products!\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        fprintf(fp, "%d %s %.2f %d %d %d ",
                p[i].id,
                p[i].name,
                p[i].price,
                p[i].quantity,
                p[i].sold,
                p[i].codeType);

        if(p[i].codeType == 1)
            fprintf(fp, "%ld\n", p[i].code.barcode);
        else
            fprintf(fp, "%s\n", p[i].code.qr);
    }

    fclose(fp);
}

/* Search product using ID */
int searchProduct(struct Product p[], int n, int id)
{
    register int i;

    for(i = 0; i < n; i++)
    {
        if(p[i].id == id)
            return i;
    }

    return -1;
}

/* Add a new product */
void addProduct(struct Product p[], int *n)
{
    if(*n >= MAX)
    {
        printf("Product limit reached!\n");
        return;
    }

    printf("Enter product ID: ");
    scanf("%d", &p[*n].id);

    if(searchProduct(p, *n, p[*n].id) != -1)
    {
        printf("Product ID already exists!\n");
        return;
    }

    printf("Enter product name (one word): ");
    scanf("%29s", p[*n].name);

    printf("Enter price: ");
    scanf("%f", &p[*n].price);

    printf("Enter quantity: ");
    scanf("%d", &p[*n].quantity);

    p[*n].sold = 0;

    printf("Choose code (1-Barcode, 2-QR): ");
    scanf("%d", &p[*n].codeType);

    if(p[*n].codeType == 1)
    {
        printf("Enter barcode: ");
        scanf("%ld", &p[*n].code.barcode);
    }
    else
    {
        p[*n].codeType = 2;

        printf("Enter QR reference: ");
        scanf("%29s", p[*n].code.qr);
    }

    (*n)++;

    saveProducts(p, *n);

    printf("Product added successfully!\n");
}

/* Display all products */
void displayProducts(struct Product p[], int n)
{
    int i;

    if(n == 0)
    {
        printf("No products available.\n");
        return;
    }

    printf("\nID\tName\tPrice\tStock\tSold\n");

    for(i = 0; i < n; i++)
    {
        printf("%d\t%s\t%.2f\t%d\t%d\n",
               p[i].id,
               p[i].name,
               p[i].price,
               p[i].quantity,
               p[i].sold);
    }
}

/* Update stock */
void updateStock(struct Product p[], int n)
{
    int id, amount, index;

    printf("Enter product ID: ");
    scanf("%d", &id);

    index = searchProduct(p, n, id);

    if(index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    printf("Enter quantity to add: ");
    scanf("%d", &amount);

    if(amount <= 0)
    {
        printf("Enter a positive quantity!\n");
        return;
    }

    p[index].quantity += amount;

    saveProducts(p, n);

    printf("Stock updated successfully!\n");
}

/* Calculate bill */
float calculateBill(float subtotal, struct Bill *b)
{
    auto float discount = 0;

    if(subtotal >= 1000)
        discount = subtotal * 0.10;

    b->subtotal = subtotal;
    b->discount = discount;
    b->tax = (subtotal - discount) * taxRate;
    b->total = subtotal - discount + b->tax;

    return b->total;
}

/* Generate invoice */
void generateInvoice(struct Customer c, struct Bill b,
                     int cartIndex[], int cartQty[],
                     int count, struct Product p[])
{
    FILE *fp;
    static int invoiceCount = 0;
    char date[20];
    int i, index;
    float amount;

    fp = fopen("invoices.txt", "a");

    if(fp == NULL)
    {
        printf("Unable to create invoice!\n");
        return;
    }

    invoiceCount++;

    getDate(date);

    printf("\n========== INVOICE ==========\n");
    printf("Invoice No: %d\n", invoiceCount);
    printf("Date: %s\n", date);
    printf("Customer: %s\n", c.name);

    fprintf(fp, "\nInvoice No: %d\n", invoiceCount);
    fprintf(fp, "Date: %s\nCustomer: %s\n",
            date, c.name);

    printf("\nProduct\tQty\tAmount\n");
    fprintf(fp, "Product\tQty\tAmount\n");

    for(i = 0; i < count; i++)
    {
        index = cartIndex[i];
        amount = p[index].price * cartQty[i];

        printf("%s\t%d\t%.2f\n",
               p[index].name,
               cartQty[i],
               amount);

        fprintf(fp, "%s\t%d\t%.2f\n",
                p[index].name,
                cartQty[i],
                amount);
    }

    printf("\nSubtotal: %.2f", b.subtotal);
    printf("\nDiscount: %.2f", b.discount);
    printf("\nTax: %.2f", b.tax);
    printf("\nTotal Bill: %.2f\n", b.total);

    fprintf(fp, "\nSubtotal: %.2f", b.subtotal);
    fprintf(fp, "\nDiscount: %.2f", b.discount);
    fprintf(fp, "\nTax: %.2f", b.tax);
    fprintf(fp, "\nTotal Bill: %.2f\n", b.total);

    fclose(fp);
}

/* Customer purchase */
void purchase(struct Product p[], int n)
{
    struct Customer c;
    struct Bill b;

    int cartIndex[MAX], cartQty[MAX];
    int count, id, qty, index, i;
    float subtotal;
    FILE *fp;
    char date[20];

    count = 0;
    subtotal = 0;

    if(n == 0)
    {
        printf("No products available!\n");
        return;
    }

    printf("Enter customer name: ");
    scanf("%29s", c.name);

    printf("Enter phone number: ");
    scanf("%14s", c.phone);

    displayProducts(p, n);

    printf("\nEnter 0 as product ID to finish purchase.\n");

    while(count < MAX)
    {
        printf("\nEnter product ID: ");
        scanf("%d", &id);

        if(id == 0)
            break;

        index = searchProduct(p, n, id);

        if(index == -1)
        {
            printf("Product not found!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);

        if(qty <= 0 || qty > p[index].quantity)
        {
            printf("Invalid quantity or insufficient stock!\n");
            continue;
        }

        cartIndex[count] = index;
        cartQty[count] = qty;

        subtotal += p[index].price * qty;
        count++;
    }

    if(count == 0)
    {
        printf("No products purchased.\n");
        return;
    }

    calculateBill(subtotal, &b);

    generateInvoice(c, b, cartIndex, cartQty, count, p);

    /* Update stock and sold quantities */
    for(i = 0; i < count; i++)
    {
        index = cartIndex[i];

        p[index].quantity -= cartQty[i];
        p[index].sold += cartQty[i];
    }

    saveProducts(p, n);

    /* Save sales details */
    fp = fopen("sales.txt", "a");

    if(fp == NULL)
    {
        printf("Unable to save sales record!\n");
        return;
    }

    getDate(date);

    for(i = 0; i < count; i++)
    {
        index = cartIndex[i];

        fprintf(fp, "%s %d %s %d %.2f\n",
                date,
                p[index].id,
                p[index].name,
                cartQty[i],
                p[index].price * cartQty[i]);
    }

    fclose(fp);

    printf("\nPurchase completed successfully!\n");
}

/* Feature 1: Low-stock warning */
void lowStockWarning(struct Product p[], int n)
{
    int i, found;

    found = 0;

    printf("\n--- LOW STOCK PRODUCTS ---\n");

    for(i = 0; i < n; i++)
    {
        if(p[i].quantity < LOW_STOCK)
        {
            printf("%s - Only %d units left!\n",
                   p[i].name, p[i].quantity);

            found = 1;
        }
    }

    if(found == 0)
        printf("No low-stock products.\n");
}

/* Feature 2: Best-selling product analysis */
void bestSellingAnalysis(struct Product p[], int n)
{
    int i, maxSold;

    if(n == 0)
    {
        printf("No products available.\n");
        return;
    }

    maxSold = 0;

    for(i = 0; i < n; i++)
    {
        if(p[i].sold > maxSold)
            maxSold = p[i].sold;
    }

    printf("\n--- BEST-SELLING PRODUCTS ---\n");

    if(maxSold == 0)
    {
        printf("No sales recorded yet.\n");
        return;
    }

    for(i = 0; i < n; i++)
    {
        if(p[i].sold == maxSold)
        {
            printf("%s - %d units sold\n",
                   p[i].name, p[i].sold);
        }
    }
}

/* Feature 3: Daily sales summary */
void dailySalesSummary(void)
{
    FILE *fp;
    char date[20], productDate[20];
    char name[30];
    int id, qty, totalItems;
    float amount, totalSales;

    fp = fopen("sales.txt", "r");

    totalItems = 0;
    totalSales = 0;

    if(fp == NULL)
    {
        printf("No sales records found.\n");
        return;
    }

    getDate(date);

    printf("\n--- DAILY SALES SUMMARY ---\n");
    printf("Date: %s\n", date);

    while(fscanf(fp, "%19s %d %29s %d %f",
                 productDate, &id, name, &qty, &amount) == 5)
    {
        if(strcmp(date, productDate) == 0)
        {
            totalSales += amount;
            totalItems += qty;
        }
    }

    printf("Total items sold: %d\n", totalItems);
    printf("Total sales amount: Rs. %.2f\n", totalSales);

    fclose(fp);
}

/* Feature 4: Unsold product tracking */
void unsoldProductTracking(struct Product p[], int n)
{
    int i, found;

    found = 0;

    printf("\n--- UNSOLD PRODUCTS ---\n");

    for(i = 0; i < n; i++)
    {
        if(p[i].sold == 0)
        {
            printf("%s - Never sold\n", p[i].name);
            found = 1;
        }
    }

    if(found == 0)
        printf("All products have recorded sales.\n");
}


/* Main function */
int main()
{
    struct Product p[MAX];
    int n, choice;

    loadProducts(p, &n);

    do
    {
        printf("\n\n===== RETAIL SHOP INVENTORY AND BILLING SYSTEM =====\n");

        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Update Stock\n");
        printf("4. Customer Purchase and Billing\n");
        printf("5. Low-Stock Warning\n");
        printf("6. Best-Selling Product Analysis\n");
        printf("7. Daily Sales Summary\n");
        printf("8. Unsold Product Tracking\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addProduct(p, &n);
                break;

            case 2:
                displayProducts(p, n);
                break;

            case 3:
                updateStock(p, n);
                break;

            case 4:
                purchase(p, n);
                break;

            case 5:
                lowStockWarning(p, n);
                break;

            case 6:
                bestSellingAnalysis(p, n);
                break;

            case 7:
                dailySalesSummary();
                break;

            case 8:
                unsoldProductTracking(p, n);
                break;

            case 9:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 9);

    return 0;
}
