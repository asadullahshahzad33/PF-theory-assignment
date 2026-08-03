#include <iostream>
#include <fstream>
using namespace std;

// PARADISE RESTAURANT - BILLING SYSTEM
// simple console based project
// made for practice, added struct, pointer, char and file handling

// struct for menu item (name, price and qty ek jagah)
struct MenuItem
{
    string name;
    int price;
    int qty;
};

// menu array
MenuItem menu[10] = {
    {"Zinger Burger", 450, 0},
    {"Pizza", 1200, 0},
    {"Chicken Roll", 300, 0},
    {"Fries", 250, 0},
    {"Biryani", 350, 0},
    {"Cold Drink", 120, 0},
    {"Ice Cream", 180, 0},
    {"Coffee", 200, 0},
    {"Sandwich", 280, 0},
    {"Tea", 100, 0}
};

// customer details, global for simplicity
string customerName;
int table;
char paymentMethod;   // C for cash, O for online


void printLine()
{
    cout << "---------------------------------------------\n";
}


void printHeading()
{
    cout << "===============================================\n";
    cout << "        PARADISE RESTAURANT BILLING\n";
    cout << "===============================================\n";
}


// reset qty of all items to 0
void resetQty()
{
    for(int i=0; i<10; i++)
    {
        menu[i].qty = 0;
    }
}


void askCustomerDetails()
{
    cout << "Enter customer name: ";
    getline(cin, customerName);

    cout << "Enter table number: ";
    cin >> table;
}


void printMenu()
{
    cout << endl;
    printLine();
    cout << "No.\tItem\t\tPrice\n";
    printLine();

    for(int i=0; i<10; i++)
    {
        cout << i+1 << "\t" << menu[i].name << "\t\tRs " << menu[i].price << endl;
    }

    printLine();
}


int isValidItem(int num)
{
    if(num < 1 || num > 10)
        return 0;
    return 1;
}


void addItem()
{
    int num, q;

    cout << "Enter item number: ";
    cin >> num;

    if(isValidItem(num) == 0)
    {
        cout << "Wrong item number. Please try again.\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> q;

    if(q <= 0)
    {
        cout << "Quantity must be more than 0.\n";
        return;
    }

    menu[num-1].qty = menu[num-1].qty + q;

    cout << "Item added successfully!\n";
}


int hasOrder()
{
    for(int i=0; i<10; i++)
    {
        if(menu[i].qty > 0)
            return 1;
    }
    return 0;
}


float calcSubTotal()
{
    float subtotal = 0;

    for(int i=0; i<10; i++)
    {
        subtotal = subtotal + menu[i].qty * menu[i].price;
    }

    return subtotal;
}


float calcGst(float subtotal)
{
    float gst = subtotal * 0.05;
    return gst;
}


float calcDiscount(float subtotal)
{
    float discount = 0;

    if(subtotal >= 5000)
        discount = subtotal * 0.10;
    else if(subtotal >= 3000)
        discount = subtotal * 0.05;
    else
        discount = 0;

    return discount;
}


void showBill()
{
    int total = 0;

    cout << endl;
    cout << "Item\t\tQty\tPrice\tTotal\n";
    printLine();

    for(int i=0; i<10; i++)
    {
        if(menu[i].qty > 0)
        {
            int t = menu[i].qty * menu[i].price;
            cout << menu[i].name << "\t\t" << menu[i].qty << "\t" << menu[i].price << "\t" << t << endl;
            total = total + t;
        }
    }

    printLine();
    cout << "Current Total: Rs " << total << endl;
}


void printReceiptItems()
{
    for(int i=0; i<10; i++)
    {
        if(menu[i].qty > 0)
        {
            cout << menu[i].name << " x" << menu[i].qty << " = Rs " << menu[i].qty * menu[i].price << endl;
        }
    }
}


float takePayment(float grandTotal)
{
    float paid;

    cout << "Enter amount paid: ";
    cin >> paid;

    while(paid < grandTotal)
    {
        cout << "Not enough money! Enter again: ";
        cin >> paid;
    }

    float change = paid - grandTotal;
    return change;
}


// asks cash or online, using char
// loop chalta rahega jab tak sahi input na aaye
char askPaymentMethod()
{
    char method;

    cout << "Payment method (C = Cash, O = Online): ";
    cin >> method;

    while(method != 'C' && method != 'c' && method != 'O' && method != 'o')
    {
        cout << "Invalid, enter C or O: ";
        cin >> method;
    }

    return method;
}


// saves receipt in a text file (file handling)
void saveReceiptToFile(float subtotal, float gst, float discount, float grandTotal, float change)
{
    ofstream outFile("sales_log.txt", ios::app);

    if(!outFile)
    {
        cout << "Could not open file.\n";
        return;
    }

    outFile << "================ RECEIPT ================\n";
    outFile << "Customer: " << customerName << endl;
    outFile << "Table No: " << table << endl;

    for(int i=0; i<10; i++)
    {
        if(menu[i].qty > 0)
            outFile << menu[i].name << " x" << menu[i].qty << " = Rs " << menu[i].qty * menu[i].price << endl;
    }

    outFile << "Sub Total   : Rs " << subtotal << endl;
    outFile << "GST (5%)    : Rs " << gst << endl;
    outFile << "Discount    : Rs " << discount << endl;
    outFile << "Grand Total : Rs " << grandTotal << endl;
    outFile << "Payment     : " << paymentMethod << endl;
    outFile << "Change      : Rs " << change << endl;
    outFile << "==========================================\n\n";

    outFile.close();

    cout << "Receipt saved in sales_log.txt\n";
}


// reads old receipts back from the file
void viewSalesHistory()
{
    ifstream inFile("sales_log.txt");

    if(!inFile)
    {
        cout << "No sales history yet.\n";
        return;
    }

    string line;
    cout << endl << "========== SALES HISTORY ==========\n";

    while(getline(inFile, line))
    {
        cout << line << endl;
    }

    inFile.close();
}


void checkout()
{
    if(hasOrder() == 0)
    {
        cout << "No order to checkout.\n";
        return;
    }

    float subtotal = calcSubTotal();
    float gst = calcGst(subtotal);
    float discount = calcDiscount(subtotal);
    float grandTotal = subtotal + gst - discount;

    cout << endl;
    cout << "================ RECEIPT ================\n";
    cout << "Customer: " << customerName << endl;
    cout << "Table No: " << table << endl;
    printLine();

    printReceiptItems();

    printLine();
    cout << "Sub Total   : Rs " << subtotal << endl;
    cout << "GST (5%)    : Rs " << gst << endl;
    cout << "Discount    : Rs " << discount << endl;
    cout << "Grand Total : Rs " << grandTotal << endl;
    printLine();

    paymentMethod = askPaymentMethod();

    float change = takePayment(grandTotal);
    cout << "Change: Rs " << change << endl;

    saveReceiptToFile(subtotal, gst, discount, grandTotal, change);

    cout << endl;
    cout << "Thank you for visiting Paradise Restaurant!\n";
    cout << "Please visit again.\n";

    resetQty();
}


void printOptions()
{
    cout << endl;
    cout << "1. Show Menu\n";
    cout << "2. Order Item\n";
    cout << "3. View Bill\n";
    cout << "4. Final Bill / Checkout\n";
    cout << "5. View Sales History\n";
    cout << "6. Exit\n";
    cout << "Enter choice: ";
}


void handleChoice(int choice)
{
    switch(choice)
    {
        case 1:
            printMenu();
            break;

        case 2:
            printMenu();
            addItem();
            break;

        case 3:
            if(hasOrder() == 1)
                showBill();
            else
                cout << "No items ordered yet.\n";
            break;

        case 4:
            checkout();
            break;

        case 5:
            viewSalesHistory();
            break;

        case 6:
            cout << endl << "Program closed. Bye!\n";
            break;

        default:
            cout << "Invalid choice, try again.\n";
    }
}


int main()
{
    int choice;

    // pointer just to show the concept, points to first item of menu
    MenuItem *ptr = menu;
    cout << "First item on menu is: " << ptr->name << endl;

    printHeading();
    askCustomerDetails();

    resetQty();

    do
    {
        printOptions();
        cin >> choice;
        handleChoice(choice);

    } while(choice != 6);

    return 0;
}
