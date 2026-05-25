#include <iostream>
#include <string>
using namespace std;

// ================= PRODUCT STRUCTURE =================
struct Product
{
    int id;
    string name;
    float price;
};

// ================= LINKED LIST NODE =================
struct Node
{
    Product data;
    Node* next;
};

// ================= QUEUE FOR ORDERS =================
class OrderQueue
{
private:
    int orders[100];
    int front, rear;

public:
    OrderQueue()
    {
        front = -1;
        rear = -1;
    }

    void placeOrder(int productId)
    {
        if (rear == 99)
        {
            cout << "Order Queue is Full!\n";
            return;
        }

        if (front == -1)
            front = 0;

        rear++;
        orders[rear] = productId;

        cout << "Order placed successfully!\n";
    }

    void processOrder()
    {
        if (front == -1 || front > rear)
        {
            cout << "No orders to process!\n";
            return;
        }

        cout << "Processing Order for Product ID: "
             << orders[front] << endl;

        front++;
    }

    void displayOrders()
    {
        if (front == -1 || front > rear)
        {
            cout << "No orders available!\n";
            return;
        }

        cout << "\nPending Orders:\n";

        for (int i = front; i <= rear; i++)
        {
            cout << "Product ID: " << orders[i] << endl;
        }
    }
};

// ================= LINKED LIST FUNCTIONS =================
Node* head = NULL;

// Add Product
void addProduct(int id, string name, float price)
{
    Node* newNode = new Node();

    newNode->data.id = id;
    newNode->data.name = name;
    newNode->data.price = price;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    cout << "Product Added Successfully!\n";
}

// Display Products
void displayProducts()
{
    if (head == NULL)
    {
        cout << "No Products Available!\n";
        return;
    }

    Node* temp = head;

    cout << "\n===== PRODUCT LIST =====\n";

    while (temp != NULL)
    {
        cout << "ID: " << temp->data.id << endl;
        cout << "Name: " << temp->data.name << endl;
        cout << "Price: Rs. " << temp->data.price << endl;
        cout << "------------------------\n";

        temp = temp->next;
    }
}

// Count Products
int countProducts()
{
    int count = 0;
    Node* temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

// Convert Linked List to Array
void copyToArray(Product arr[])
{
    Node* temp = head;
    int i = 0;

    while (temp != NULL)
    {
        arr[i] = temp->data;
        temp = temp->next;
        i++;
    }
}

// ================= BUBBLE SORT =================
void bubbleSort(Product arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j].price > arr[j + 1].price)
            {
                Product temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Display Sorted Products
void displaySortedProducts()
{
    int n = countProducts();

    if (n == 0)
    {
        cout << "No Products Available!\n";
        return;
    }

    Product arr[100];

    copyToArray(arr);

    bubbleSort(arr, n);

    cout << "\n===== PRODUCTS SORTED BY PRICE =====\n";

    for (int i = 0; i < n; i++)
    {
        cout << "ID: " << arr[i].id << endl;
        cout << "Name: " << arr[i].name << endl;
        cout << "Price: Rs. " << arr[i].price << endl;
        cout << "------------------------\n";
    }
}

// ================= LINEAR SEARCH =================
void linearSearch(string searchName)
{
    Node* temp = head;
    bool found = false;

    while (temp != NULL)
    {
        if (temp->data.name == searchName)
        {
            cout << "\nProduct Found!\n";
            cout << "ID: " << temp->data.id << endl;
            cout << "Name: " << temp->data.name << endl;
            cout << "Price: Rs. " << temp->data.price << endl;

            found = true;
            break;
        }

        temp = temp->next;
    }

    if (!found)
    {
        cout << "Product Not Found!\n";
    }
}

// ================= MAIN FUNCTION =================
int main()
{
    OrderQueue orders;

    int choice;
    int id;
    string name;
    float price;

    do
    {
        cout << "\n========== E-COMMERCE SYSTEM ==========\n";
        cout << "1. Add Product\n";
        cout << "2. Display Products\n";
        cout << "3. Sort Products by Price\n";
        cout << "4. Search Product\n";
        cout << "5. Place Order\n";
        cout << "6. Process Order\n";
        cout << "7. Display Pending Orders\n";
        cout << "8. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter Product ID: ";
            cin >> id;

            cin.ignore();

            cout << "Enter Product Name: ";
            getline(cin, name);

            cout << "Enter Product Price: ";
            cin >> price;

            addProduct(id, name, price);
            break;

        case 2:
            displayProducts();
            break;

        case 3:
            displaySortedProducts();
            break;

        case 4:
            cin.ignore();

            cout << "Enter Product Name to Search: ";
            getline(cin, name);

            linearSearch(name);
            break;

        case 5:
            cout << "Enter Product ID to Order: ";
            cin >> id;

            orders.placeOrder(id);
            break;

        case 6:
            orders.processOrder();
            break;

        case 7:
            orders.displayOrders();
            break;

        case 8:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 8);

    return 0;
}