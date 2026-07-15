/*
 * RESTAURANT BILLING SYSTEM
 * --------------------------------
 * Structure of this file:
 *   1. Includes & constants
 *   2. Global data (menu, tables, sales)
 *   3. Function prototypes (grouped by feature, so you can see
 *      everything the program does at a glance)
 *   4. main()
 *   5. Function definitions, in the same order as the prototypes
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#include <termios.h>
#endif

/* ---------- 1. CONSTANTS ---------- */
#define MAX_ITEMS       100
#define MAX_TABLES      20
#define MAX_ORDER_ITEMS 100
#define MAX_BILLS       100
#define VAT_RATE        0.13f

/* ---------- 2. GLOBAL DATA ---------- */

/* Food menu */
char  foodName[MAX_ITEMS][50];
float foodPrice[MAX_ITEMS];
int   itemCount = 0;

/* Tables */
int tableStatus[MAX_TABLES] = {0};   /* 0 = Available, 1 = Occupied */
int totalTables = 0;

/* Orders: orderItem/orderQty[table][slot] */
int orderItem[MAX_TABLES][MAX_ORDER_ITEMS];
int orderQty[MAX_TABLES][MAX_ORDER_ITEMS];
int orderCount[MAX_TABLES] = {0};

/* Sales history */
struct SalesRecord
{
    int   billNo;
    int   tableNo;
    int   itemCount;
    char  itemName[MAX_ORDER_ITEMS][50];
    int   quantity[MAX_ORDER_ITEMS];
    float price[MAX_ORDER_ITEMS];
    float subtotal;
    float vat;
    float grandTotal;
};

struct SalesRecord sales[MAX_BILLS];
int   salesCount = 0;
int   nextBillNo = 1;
float totalSales = 0.0f;
float totalVAT   = 0.0f;

/* ---------- 3. FUNCTION PROTOTYPES ---------- */

/* Small helpers used everywhere */
void clearScreen(void);
void pause_(void);
void flushInput(void);
int  readIntInRange(const char *prompt, int min, int max);
int  readYesNo(const char *prompt);
void readPassword(char password[], int maxLen);
void sleepSeconds(int seconds);

/* Food menu screens */
void addFoodItem(void);
void displayFoodMenu(void);
void deleteFoodItem(void);

/* Table management screens */
void viewTableStatus(void);
void occupyTables(void);
void freeTables(void);
void manageTables(void);

/* Orders */
void viewOrders(void);
void takeOrder(void);

/* Billing */
void performBilling(void);

/* Sales record screens */
void viewAllSales(void);
void searchBill(void);
void viewTotalSales(void);
void salesRecordMenu(void);

/* Top-level menu and login */
void menu(void);

/* ---------- 4. MAIN ---------- */

int main(void)
{
    char username[30], password[30];
    const char correctUsername[] = "systembilling";
    const char correctPassword[] = "12345";

    while (1)
    {
        int chances = 4;

        while (chances > 0)
        {
            printf("Enter Username: ");
            scanf("%29s", username);

            printf("Enter Password: ");
            readPassword(password, sizeof(password));
            clearScreen();

            if (strcmp(username, correctUsername) == 0 &&
                strcmp(password, correctPassword) == 0)
            {
                printf("=========================================\n");
                printf("WELCOME TO RESTAURANT BILLING SYSTEM\n");
                printf("=========================================\n");
                printf("Loading......\n");
                sleepSeconds(4);
                clearScreen();

                menu();
                break;
            }

            chances--;
            printf("Incorrect Username or Password!\n");

            if (chances > 0)
            {
                printf("Chances Left: %d\n", chances);
                printf("Try Again...\n\n");
            }
        }

        if (chances == 0)
        {
            printf("\nYou have used all 4 login attempts.\n");
            printf("Please wait 10 seconds to try again...");
            sleepSeconds(10);
            clearScreen();
        }
    }

    return 0;
}

/* ---------- 5. FUNCTION DEFINITIONS ---------- */

/* ===== Small helpers ===== */

void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_(void)
{
    printf("\nPress Enter to return...");
    while (getchar() != '\n') { }
}

void flushInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* Keeps asking until the user types a number between min and max. */
int readIntInRange(const char *prompt, int min, int max)
{
    int value;

    while (1)
    {
        printf("%s", prompt);

        if (scanf("%d", &value) == 1)
        {
            flushInput();
            if (value >= min && value <= max)
                return value;
        }
        else
        {
            flushInput();
        }

        printf("\nInvalid input! Please try again.\n\n");
    }
}

/* Keeps asking until the user types Y or N. Returns 1 for yes, 0 for no. */
int readYesNo(const char *prompt)
{
    char ch;

    while (1)
    {
        printf("%s", prompt);
        scanf(" %c", &ch);
        flushInput();

        if (ch == 'y' || ch == 'Y') return 1;
        if (ch == 'n' || ch == 'N') return 0;

        printf("Invalid choice!\n");
    }
}

/* Reads a password, showing '*' instead of the real characters.
 * Windows uses conio's getch(); Linux/Mac use termios to hide input. */
#ifdef _WIN32
void readPassword(char password[], int maxLen)
{
    int i = 0;
    char ch;

    while (1)
    {
        ch = getch();

        if (ch == '\r')
        {
            password[i] = '\0';
            printf("\n");
            break;
        }
        else if (ch == '\b')
        {
            if (i > 0) { i--; printf("\b \b"); }
        }
        else if (i < maxLen - 1)
        {
            password[i++] = ch;
            printf("*");
        }
    }
}
#else
void readPassword(char password[], int maxLen)
{
    struct termios oldt, newt;
    int i = 0;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (1)
    {
        ch = getchar();

        if (ch == '\n' || ch == '\r')
        {
            password[i] = '\0';
            printf("\n");
            break;
        }
        else if (ch == 127 || ch == '\b')
        {
            if (i > 0) { i--; printf("\b \b"); }
        }
        else if (i < maxLen - 1)
        {
            password[i++] = ch;
            printf("*");
        }
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}
#endif

void sleepSeconds(int seconds)
{
#ifdef _WIN32
    Sleep(seconds * 1000);
#else
    sleep(seconds);
#endif
}

/* ===== Food menu ===== */

void addFoodItem(void)
{
    int n = readIntInRange("How many food items do you want to add? ", 1, MAX_ITEMS);

    if (itemCount + n > MAX_ITEMS)
    {
        printf("\nOnly %d more item(s) can be added.\n", MAX_ITEMS - itemCount);
        n = MAX_ITEMS - itemCount;
        if (n <= 0) return;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nFood Item %d\n", i + 1);

        printf("Enter Food Name: ");
        scanf(" %49[^\n]", foodName[itemCount]);
        flushInput();

        printf("Enter Price: ");
        scanf("%f", &foodPrice[itemCount]);
        flushInput();

        itemCount++;
    }

    printf("\n%d food item(s) added successfully!\n", n);
}

void displayFoodMenu(void)
{
    if (itemCount == 0)
    {
        printf("No food items available.\n");
        return;
    }


    printf("=========== FOOD MENU ===========\n");
    printf("%-5s %-25s %-10s\n", "No.", "Food Item", "Price");
    printf("---------------------------------------------\n");

    for (int i = 0; i < itemCount; i++)
    {
        printf("%-5d %-25s Rs. %.2f\n", i + 1, foodName[i], foodPrice[i]);
    
    }

    printf("---------------------------------------------\n");
}

void deleteFoodItem(void)
{
    if (itemCount == 0)
    {
        printf("No food items available.\n");
        return;
    }

    int n = readIntInRange("How many food items do you want to delete? ", 1, itemCount);

    for (int j = 0; j < n; j++)
    {
        displayFoodMenu();
        int choice = readIntInRange("Which item do you want to delete? ", 1, itemCount);

        for (int i = choice - 1; i < itemCount - 1; i++)
        {
            strcpy(foodName[i], foodName[i + 1]);
            foodPrice[i] = foodPrice[i + 1];
        }

        itemCount--;
        printf("\nItem deleted successfully!\n");
    }
}

/* ===== Table management ===== */

void viewTableStatus(void)
{
    if (totalTables == 0)
    {
        printf("No tables have been created yet.\n");
        return;
    }

    printf("========== TABLE STATUS ==========\n");
    for (int i = 0; i < totalTables; i++)
        printf("Table %d : %s\n", i + 1, tableStatus[i] ? "Occupied" : "Available");
}

void occupyTables(void)
{
    if (totalTables == 0)
        totalTables = readIntInRange("Enter total number of tables in your restaurant: ", 1, MAX_TABLES);

    int available = 0;
    for (int i = 0; i < totalTables; i++)
        if (tableStatus[i] == 0) available++;

    if (available == 0)
    {
        printf("No tables are available.\n");
        return;
    }

    int toOccupy = readIntInRange("Enter total tables to occupy: ", 1, available);

    for (int i = 0; i < toOccupy; )
    {
        viewTableStatus();
        printf("\nEnter table number to occupy (%d of %d): ", i + 1, toOccupy);
        int tableNo = readIntInRange("", 1, totalTables);

        if (tableStatus[tableNo - 1] == 1)
            printf("Table %d is already occupied!\n", tableNo);
        else
        {
            tableStatus[tableNo - 1] = 1;
            printf("Table %d occupied successfully.\n", tableNo);
            i++;
        }
    }
}

void freeTables(void)
{
    int occupied = 0;
    for (int i = 0; i < totalTables; i++)
        if (tableStatus[i] == 1) occupied++;

    if (occupied == 0)
    {
        printf("No occupied tables found.\n");
        return;
    }

    int toFree = readIntInRange("Enter total tables to free: ", 1, occupied);

    for (int i = 0; i < toFree; )
    {
        printf("\n===== OCCUPIED TABLES =====\n");
        for (int j = 0; j < totalTables; j++)
            if (tableStatus[j] == 1) printf("Table %d\n", j + 1);

        printf("\nEnter table number to free (%d of %d): ", i + 1, toFree);
        int tableNo = readIntInRange("", 1, totalTables);

        if (tableStatus[tableNo - 1] == 0)
        {
            printf("Table %d is already available!\n", tableNo);
            continue;
        }

        if (orderCount[tableNo - 1] > 0)
        {
            printf("This table has an order.\n");
            if (!readYesNo("Do you really want to free it? (Y/N): "))
            {
                printf("Thanks for your confirmation.\n");
                sleepSeconds(2);
                break;
            }
            orderCount[tableNo - 1] = 0;
        }

        tableStatus[tableNo - 1] = 0;
        printf("Table %d freed successfully.\n", tableNo);
        i++;
    }
}

void manageTables(void)
{
    while (1)
    {
        clearScreen();
        printf("========== MANAGE TABLES ==========\n");
        printf("1. View Table Status\n");
        printf("2. Occupy Table\n");
        printf("3. Free Table\n");
        printf("4. Return to Main Menu\n");
        printf("===================================\n");

        int choice = readIntInRange("Enter your choice: ", 1, 4);
        clearScreen();

        switch (choice)
        {
            case 1: viewTableStatus(); pause_(); break;
            case 2: occupyTables();    pause_(); break;
            case 3: freeTables();      pause_(); break;
            case 4: return;
        }
    }
}

/* ===== Orders ===== */

void viewOrders(void)
{
    int found = 0;

    printf("=========== PENDING ORDERS ===========\n\n");

    for (int i = 0; i < totalTables; i++)
    {
        if (orderCount[i] == 0) continue;
        found = 1;

        printf("Table %d\n", i + 1);
        printf("%-5s %-25s %-10s %-10s\n", "No.", "Food Item", "Qty", "Price");
        printf("-------------------------------------------------------\n");

        for (int j = 0; j < orderCount[i]; j++)
        {
            int item = orderItem[i][j];
            printf("%-5d %-25s %-10d Rs. %.2f\n",
                   j + 1, foodName[item], orderQty[i][j],
                   foodPrice[item] * orderQty[i][j]);
        }
        printf("-------------------------------------------------------\n\n");
    }

    if (!found) printf("No pending orders found.\n");
}

void takeOrder(void)
{
    if (itemCount == 0)
    {
        printf("=========================================\n");
        printf("Please add food items to menu first.\n");
        printf("You cannot take an order without a menu.\n");
        printf("=========================================\n");
        pause_();
        return;
    }

    printf("=========== TAKE ORDER ===========\n\n");

    int occupied = 0;
    for (int i = 0; i < totalTables; i++)
        if (tableStatus[i] == 1) { printf("Table %d\n", i + 1); occupied = 1; }

    if (!occupied)
    {
        printf("\nNo occupied tables found.\n");
        pause_();
        return;
    }

    int tableNo;
    while (1)
    {
        tableNo = readIntInRange("\nEnter occupied table number: ", 1, totalTables);
        if (tableStatus[tableNo - 1] == 1) break;
        printf("Invalid occupied table! Please choose again.\n");
    }

    if (orderCount[tableNo - 1] > 0)
    {
        if (!readYesNo("\nThis table already has an order.\nDo you want to add more items to the previous order? (Y/N): "))
        {
            clearScreen();
            printf("=========================================\n");
            printf("Thanks for your confirmation.\n");
            printf("=========================================\n");
            pause_();
            return;
        }
    }

    clearScreen();
    displayFoodMenu();

    int totalItems = readIntInRange("\nHow many different food items to order? ", 1, itemCount);
    float grandTotal = 0;

    for (int i = 0; i < orderCount[tableNo - 1]; i++)
    {
        int idx = orderItem[tableNo - 1][i];
        grandTotal += foodPrice[idx] * orderQty[tableNo - 1][i];
    }

    for (int i = 0; i < totalItems; i++)
    {
        if (orderCount[tableNo - 1] >= MAX_ORDER_ITEMS)
        {
            printf("This table's order is full; cannot add more items.\n");
            break;
        }

        char prompt[40];
        snprintf(prompt, sizeof(prompt), "\nChoose Item %d: ", i + 1);
        int itemNo = readIntInRange(prompt, 1, itemCount);
        int qty    = readIntInRange("Enter Quantity: ", 1, 100000);

        int pos = orderCount[tableNo - 1];
        orderItem[tableNo - 1][pos] = itemNo - 1;
        orderQty[tableNo - 1][pos]  = qty;
        orderCount[tableNo - 1]++;

        grandTotal += foodPrice[itemNo - 1] * qty;
    }

    clearScreen();
    printf("=========== ORDER SUMMARY ===========\n\n");
    printf("Table Number : %d\n\n", tableNo);
    printf("%-5s %-25s %-10s %-10s\n", "No.", "Food Item", "Qty", "Price");
    printf("--------------------------------------------------------------\n");

    for (int i = 0; i < orderCount[tableNo - 1]; i++)
    {
        int j = orderItem[tableNo - 1][i];
        printf("%-5d %-25s %-10d Rs. %.2f\n",
               i + 1, foodName[j], orderQty[tableNo - 1][i],
               foodPrice[j] * orderQty[tableNo - 1][i]);
    }

    printf("--------------------------------------------------------------\n");
    printf("Grand Total : Rs. %.2f\n", grandTotal);
    printf("\n*****************************************\n");
    printf("        ORDER SUCCESSFUL!\n");
    printf("*****************************************\n");
    pause_();
}

/* ===== Billing ===== */

void performBilling(void)
{
    int found = 0;

    printf("=========== PERFORM BILLING ===========\n\n");

    for (int i = 0; i < totalTables; i++)
        if (tableStatus[i] == 1 && orderCount[i] > 0) { printf("Table %d\n", i + 1); found = 1; }

    if (!found)
    {
        printf("No pending bills found.\n");
        pause_();
        return;
    }

    int tableNo;
    while (1)
    {
        tableNo = readIntInRange("\nEnter table number for billing: ", 1, totalTables);
        if (tableStatus[tableNo - 1] == 1 && orderCount[tableNo - 1] > 0) break;
        printf("\nInvalid table number!\nPlease enter a valid table number.\n\n");
    }

    clearScreen();
    printf("=============== BILL ===============\n\n");
    printf("Table Number : %d\n\n", tableNo);
    printf("%-5s %-25s %-8s %-10s\n", "No.", "Food Item", "Qty", "Price");
    printf("-----------------------------------------------------------\n");

    float subtotal = 0;
    for (int i = 0; i < orderCount[tableNo - 1]; i++)
    {
        int j = orderItem[tableNo - 1][i];
        printf("%-5d %-25s %-8d Rs. %.2f\n",
               i + 1, foodName[j], orderQty[tableNo - 1][i],
               foodPrice[j] * orderQty[tableNo - 1][i]);
        subtotal += foodPrice[j] * orderQty[tableNo - 1][i];
    }

    printf("-----------------------------------------------------------\n");

    float vat = subtotal * VAT_RATE;
    float grandTotal = subtotal + vat;

    printf("Subtotal      : Rs. %.2f\n", subtotal);
    printf("VAT (13%%)     : Rs. %.2f\n", vat);
    printf("------------------------------------\n");
    printf("Grand Total   : Rs. %.2f\n", grandTotal);

    /* Payment */
    float amountReceived;
    while (1)
    {
        printf("\n=========== PAYMENT ===========\n");
        printf("Grand Total      : Rs. %.2f\n", grandTotal);
        printf("Enter Amount Received : ");
        scanf("%f", &amountReceived);
        flushInput();

        if (amountReceived >= grandTotal) break;
        printf("\nInsufficient Amount!\nPlease enter a sufficient amount.\n\n");
    }

    float returnAmount = amountReceived - grandTotal;
    printf("\nGrand Total      : Rs. %.2f\n", grandTotal);
    printf("Amount Received  : Rs. %.2f\n", amountReceived);
    printf("Return Amount    : Rs. %.2f\n", returnAmount);

    int confirmed = readIntInRange("\nConfirm Payment?\n1. Yes\n2. No\nEnter Choice : ", 1, 2) == 1;

    if (!confirmed)
    {
        printf("\nPayment Cancelled.\nReturning to Main Menu...\n");
        sleepSeconds(2);
        clearScreen();
        return;
    }

    if (salesCount >= MAX_BILLS)
    {
        printf("\nSales record storage is full; bill not archived, but table is cleared.\n");
    }
    else
    {
        struct SalesRecord *rec = &sales[salesCount];
        rec->billNo    = nextBillNo++;
        rec->tableNo   = tableNo;
        rec->itemCount = orderCount[tableNo - 1];

        for (int i = 0; i < orderCount[tableNo - 1]; i++)
        {
            int j = orderItem[tableNo - 1][i];
            strcpy(rec->itemName[i], foodName[j]);
            rec->quantity[i] = orderQty[tableNo - 1][i];
            rec->price[i]    = foodPrice[j] * orderQty[tableNo - 1][i];
        }

        rec->subtotal   = subtotal;
        rec->vat        = vat;
        rec->grandTotal = grandTotal;

        totalSales += grandTotal;
        totalVAT   += vat;
        salesCount++;

        printf("\nPayment Successful!\nReceipt Generated Successfully!\n");
        printf("\nBill No : %d\n", nextBillNo - 1);
    }

    tableStatus[tableNo - 1] = 0;
    orderCount[tableNo - 1]  = 0;
    printf("Table %d is now Available.\n", tableNo);

    sleepSeconds(3);
    clearScreen();
}

/* ===== Sales record ===== */

void viewAllSales(void)
{
    if (salesCount == 0)
    {
        printf("No Sales Record Found.\n");
        return;
    }

    for (int i = 0; i < salesCount; i++)
    {
        printf("============== SALES RECORD ==============\n\n");
        printf("Bill No. : %d\n", sales[i].billNo);
        printf("Table No.: %d\n", sales[i].tableNo);
        printf("Items    : %d\n", sales[i].itemCount);
        printf("Amount   : Rs. %.2f\n", sales[i].grandTotal);
        printf("\n------------------------------------------\n\n");
    }

    printf("Total Bills : %d\n", salesCount);
}

void searchBill(void)
{
    if (salesCount == 0)
    {
        printf("No Sales Record Found.\n");
        return;
    }

    int billSearch;
    printf("Enter Bill Number : ");
    scanf("%d", &billSearch);
    flushInput();

    for (int i = 0; i < salesCount; i++)
    {
        if (sales[i].billNo != billSearch) continue;

        printf("\n============= BILL DETAILS =============\n\n");
        printf("Bill Number : %d\n", sales[i].billNo);
        printf("Table Number : %d\n\n", sales[i].tableNo);
        printf("%-25s %-10s %-10s\n", "Food Item", "Qty", "Price");
        printf("-----------------------------------------------\n");

        for (int j = 0; j < sales[i].itemCount; j++)
            printf("%-25s %-10d Rs. %.2f\n",
                   sales[i].itemName[j], sales[i].quantity[j], sales[i].price[j]);

        printf("-----------------------------------------------\n");
        printf("Subtotal : Rs. %.2f\n", sales[i].subtotal);
        printf("VAT      : Rs. %.2f\n", sales[i].vat);
        printf("Grand Total : Rs. %.2f\n", sales[i].grandTotal);
        return;
    }

    printf("Bill Not Found.\n");
}

void viewTotalSales(void)
{
    printf("============= TODAY'S SALES =============\n\n");
    printf("Total Bills Completed : %d\n\n", salesCount);
    printf("Gross Sales : Rs. %.2f\n\n", totalSales);
    printf("VAT Collected : Rs. %.2f\n\n", totalVAT);
    printf("Net Sales : Rs. %.2f\n", totalSales - totalVAT);
    printf("\n=========================================\n");
}

void salesRecordMenu(void)
{
    while (1)
    {
        clearScreen();
        printf("============== SALES RECORD ==============\n\n");
        printf("1. View All Sales\n");
        printf("2. Search Bill Number\n");
        printf("3. View Total Sales\n");
        printf("4. Return to Main Menu\n");

        int choice = readIntInRange("\nEnter your choice : ", 1, 4);
        clearScreen();

        switch (choice)
        {
            case 1: viewAllSales();   pause_(); break;
            case 2: searchBill();     pause_(); break;
            case 3: viewTotalSales(); pause_(); break;
            case 4: return;
        }
    }
}

/* ===== Top-level menu ===== */

void menu(void)
{
    while (1)
    {
        printf("=============== MAIN MENU ===============\n");
        printf("1. View Orders\n");
        printf("2. Add Items to Menu\n");
        printf("3. Display Menu\n");
        printf("4. Delete Items\n");
        printf("5. Manage Tables\n");
        printf("6. Take Order\n");
        printf("7. Perform Billing\n");
        printf("8. Sales Record\n");
        printf("9. Logout\n");
        printf("=========================================\n");

        int choice = readIntInRange("Enter your choice: ", 1, 9);
        clearScreen();

        switch (choice)
        {
            case 1: viewOrders();      pause_(); clearScreen(); break;
            case 2: addFoodItem();     pause_(); clearScreen(); break;
            case 3: displayFoodMenu(); pause_(); clearScreen(); break;
            case 4: deleteFoodItem();  pause_(); clearScreen(); break;
            case 5: manageTables();    clearScreen(); break;
            case 6: takeOrder();       clearScreen(); break;
            case 7: performBilling();  clearScreen(); break;
            case 8: salesRecordMenu(); clearScreen(); break;
            case 9:
                printf("Logging out...\n");
                sleepSeconds(3);
                clearScreen();
                return;
        }
    }
}