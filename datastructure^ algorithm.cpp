#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>

using namespace std;

// Account structure for user authentication
struct Account {
    string username;
    string password;
    bool isAdmin;
};

// Product structure for linked list and array
struct Product {
    int id;
    string name;
    string brand;
    string category;
    double price;
    int quantity;
    string unit;
    string dateTimeAdded;
    Product* next;
    Product* prev;
};

// Global accounts storage
const int MAX_ACCOUNTS = 100;
Account accounts[MAX_ACCOUNTS] = {{"admin", "admin123", true}};
int accountCount = 1;

// Global product list (for doubly linked list)
Product* start = NULL;
Product* End = NULL;
int productCount = 0;
int nextProductID = 1; // Shared ID counter for both array and linked list

// Array-based product storage
const int MAX_PRODUCTS = 100;
Product productArray[MAX_PRODUCTS];
int arrayCount = 0;

// Get current timestamp
string getCurrentDateTime() {
    time_t now = time(0);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

// Update IDs across both linked list and array to ensure uniqueness
void updateIDs() {
    // Update linked list IDs
    Product* temp = start;
    int id = 1;
    while (temp != NULL) {
        temp->id = id++;
        temp = temp->next;
    }

    // Update array IDs
    for (int i = 0; i < arrayCount; i++) {
        productArray[i].id = id++;
    }

    // Set nextProductID to the next available ID
    nextProductID = id;
}

// Insert product into the doubly linked list (at the end)
void insertProductToList(string name, string brand, string category, double price, int quantity, string unit, string dateTime) {
    Product* newProduct = new Product{nextProductID, name, brand, category, price, quantity, unit, dateTime, NULL, NULL};
    if (start == NULL) {
        start = newProduct;
        End = newProduct;
    } else {
        newProduct->prev = End;
        End->next = newProduct;
        End = newProduct;
    }
    productCount++;
    nextProductID++; // Increment shared ID counter
    updateIDs(); // Ensure all IDs remain unique
}

// Insert product into the array
void insertProductToArray(string name, string brand, string category, double price, int quantity, string unit, string dateTime) {
    if (arrayCount >= MAX_PRODUCTS) {
        cout << "Array is full! Cannot add more products.\n";
        return;
    }
    // Use nextProductID for array insertion to ensure unique IDs
    productArray[arrayCount] = {nextProductID, name, brand, category, price, quantity, unit, dateTime, NULL, NULL};
    arrayCount++;
    nextProductID++; // Increment shared ID counter
    updateIDs(); // Ensure all IDs remain unique
    cout << "Product added to array successfully!\n";
}

// Add product (choose array or linked list)
void addProduct() {
    int choice;
    cout << "\nAdd Product Options:\n";
    cout << "1. Add using Array\n";
    cout << "2. Add using Doubly Linked List\n";
    cout << "Enter your choice: ";
    cin >> choice;

    string name, brand, category, unit, dateTime;
    double price;
    int quantity;

    cout << "Enter product name: ";
    cin >> name;
    cout << "Enter brand: ";
    cin >> brand;
    cout << "Enter category: ";
    cin >> category;
    cout << "Enter price: ";
    cin >> price;
    cout << "Enter quantity: ";
    cin >> quantity;
    cout << "Enter unit: ";
    cin >> unit;
    dateTime = getCurrentDateTime();

    if (choice == 1) {
        insertProductToArray(name, brand, category, price, quantity, unit, dateTime);
    } else if (choice == 2) {
        insertProductToList(name, brand, category, price, quantity, unit, dateTime);
    } else {
        cout << "Invalid choice!\n";
    }
}
// Convert array to temporary doubly linked list for display
Product* arrayToDoublyLinkedList() {
    Product* tempStart = NULL;
    Product* tempEnd = NULL;
    for (int i = 0; i < arrayCount; i++) {
        Product* newProduct = new Product{
            productArray[i].id,
            productArray[i].name,
            productArray[i].brand,
            productArray[i].category,
            productArray[i].price,
            productArray[i].quantity,
            productArray[i].unit,
            productArray[i].dateTimeAdded
        };
        if (tempStart == NULL) {
            tempStart = newProduct;
            tempEnd = newProduct;
        } else {
            newProduct->prev = tempEnd;
            tempEnd->next = newProduct;
            tempEnd = newProduct;
        }
    }
    return tempStart;
}

// Convert doubly linked list to temporary array
void linkedListToArray(Product* tempArray, int& tempArrayCount) {
    tempArrayCount = 0;
    Product* temp = start;
    while (temp != NULL && tempArrayCount < MAX_PRODUCTS) {
        tempArray[tempArrayCount] = *temp;
        tempArray[tempArrayCount].next = NULL;
        tempArray[tempArrayCount].prev = NULL;
        tempArrayCount++;
        temp = temp->next;
    }
}

// Free temporary doubly linked list
void freeTempDoublyLinkedList(Product* tempStart) {
    Product* current = tempStart;
    while (current != NULL) {
        Product* next = current->next;
        delete current;
        current = next;
    }
}

// Combine array and linked list into a temporary array
void combineProducts(Product* tempArray, int& tempArrayCount) {
    tempArrayCount = 0;

    // Copy array products
    for (int i = 0; i < arrayCount; i++) {
        tempArray[tempArrayCount] = productArray[i];
        tempArray[tempArrayCount].next = NULL;
        tempArray[tempArrayCount].prev = NULL;
        tempArrayCount++;
    }

    // Copy linked list products
    Product* temp = start;
    while (temp != NULL && tempArrayCount < MAX_PRODUCTS * 2) {
        tempArray[tempArrayCount] = *temp;
        tempArray[tempArrayCount].next = NULL;
        tempArray[tempArrayCount].prev = NULL;
        tempArrayCount++;
        temp = temp->next;
    }
}

// Display all products (from both array and linked list)
void displayAllProducts() {
    int choice;
    cout << "\nDisplay Products Options:\n";
    cout << "1. Display using Array\n";
    cout << "2. Display using Doubly Linked List\n";
    cout << "Enter your choice: ";
    cin >> choice;

    // Combine products into a temporary array
    Product tempArray[MAX_PRODUCTS * 2];
    int tempArrayCount = 0;
    combineProducts(tempArray, tempArrayCount);

    if (tempArrayCount == 0) {
        cout << "No products available in either array or linked list.\n";
        return;
    }

    cout << "\nAll Products:\n";
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
         << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";

         if (choice == 1) {
        // Display as array
        for (int i = 0; i < tempArrayCount; i++) {
            cout << setw(5) << tempArray[i].id << setw(20) << tempArray[i].name << setw(15) << tempArray[i].brand
                 << setw(15) << tempArray[i].category << setw(10) << tempArray[i].price << setw(10) << tempArray[i].quantity
                 << setw(10) << tempArray[i].unit << setw(20) << tempArray[i].dateTimeAdded << endl;
        }
    } else if (choice == 2) {
        // Convert to temporary doubly linked list
        Product* tempStart = NULL;
        Product* tempEnd = NULL;
        for (int i = 0; i < tempArrayCount; i++) {
            Product* newProduct = new Product{
                tempArray[i].id,
                tempArray[i].name,
                tempArray[i].brand,
                tempArray[i].category,
                tempArray[i].price,
                tempArray[i].quantity,
                tempArray[i].unit,
                tempArray[i].dateTimeAdded,
                NULL,
                NULL
            };
            if (tempStart == NULL) {
                tempStart = newProduct;
                tempEnd = newProduct;
            } else {
                newProduct->prev = tempEnd;
                tempEnd->next = newProduct;
                tempEnd = newProduct;
            }
        }

        // Display from temporary linked list
        Product* temp = tempStart;
        while (temp != NULL) {
            cout << setw(5) << temp->id << setw(20) << temp->name << setw(15) << temp->brand
                 << setw(15) << temp->category << setw(10) << temp->price << setw(10) << temp->quantity
                 << setw(10) << temp->unit << setw(20) << temp->dateTimeAdded << endl;
            temp = temp->next;
        }

        // Free temporary linked list
        freeTempDoublyLinkedList(tempStart);
    } else {
        cout << "Invalid choice!\n";
    }
}

// Update product quantity in array or linked list
void updateProductQuantity() {
    string name;
    int newQuantity;
    bool found = false;

    cout << "Enter product name to update quantity: ";
    cin >> name;

    // Search in array
    for (int i = 0; i < arrayCount; i++) {
        if (productArray[i].name == name) {
            cout << "Product found in array:\n";
            cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
                 << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";
            cout << setw(5) << productArray[i].id << setw(20) << productArray[i].name << setw(15) << productArray[i].brand
                 << setw(15) << productArray[i].category << setw(10) << productArray[i].price << setw(10) << productArray[i].quantity
                 << setw(10) << productArray[i].unit << setw(20) << productArray[i].dateTimeAdded << endl;

            cout << "Enter new quantity: ";
            cin >> newQuantity;
            if (newQuantity >= 0) {
                productArray[i].quantity = newQuantity;
                cout << "Quantity updated successfully in array!\n";
            } else {
                cout << "Invalid quantity! Quantity must be non-negative.\n";
            }
            found = true;
            return;
        }
    }

    // Search in linked list
    Product* temp = start;
    while (temp != NULL) {
        if (temp->name == name) {
            cout << "Product found in doubly linked list:\n";
            cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
                 << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";
            cout << setw(5) << temp->id << setw(20) << temp->name << setw(15) << temp->brand
                 << setw(15) << temp->category << setw(10) << temp->price << setw(10) << temp->quantity
                 << setw(10) << temp->unit << setw(20) << temp->dateTimeAdded << endl;

                 cout << "Enter new quantity: ";
            cin >> newQuantity;
            if (newQuantity >= 0) {
                temp->quantity = newQuantity;
                cout << "Quantity updated successfully in linked list!\n";
            } else {
                cout << "Invalid quantity! Quantity must be non-negative.\n";
            }
            found = true;
            return;
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "Product '" << name << "' not found in either array or linked list.\n";
    }
}

// Delete product from array or linked list
void deleteProduct() {
    string name;
    bool found = false;

    cout << "Enter product name to delete: ";
    cin >> name;

    // Search and delete in array
    for (int i = 0; i < arrayCount; i++) {
        if (productArray[i].name == name) {
            cout << "Product found in array:\n";
            cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
                 << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";
            cout << setw(5) << productArray[i].id << setw(20) << productArray[i].name << setw(15) << productArray[i].brand
                 << setw(15) << productArray[i].category << setw(10) << productArray[i].price << setw(10) << productArray[i].quantity
                 << setw(10) << productArray[i].unit << setw(20) << productArray[i].dateTimeAdded << endl;

            // Shift elements to fill the gap
            for (int j = i; j < arrayCount - 1; j++) {
                productArray[j] = productArray[j + 1];
            }
            arrayCount--;
            updateIDs(); // Update IDs across both structures
            cout << "Product '" << name << "' deleted successfully from array!\n";
            found = true;
            return;
        }
    }

    // Search and delete in linked list
    Product* temp = start;
    while (temp != NULL) {
        if (temp->name == name) {
            cout << "Product found in doubly linked list:\n";
            cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
                 << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";
            cout << setw(5) << temp->id << setw(20) << temp->name << setw(15) << temp->brand
                 << setw(15) << temp->category << setw(10) << temp->price << setw(10) << temp->quantity
                 << setw(10) << temp->unit << setw(20) << temp->dateTimeAdded << endl;

            // Adjust pointers for deletion
            if (temp == start && temp == End) {
                // Only one node
                start = NULL;
                End = NULL;
            } else if (temp == start) {
                // Delete first node
                start = temp->next;
                start->prev = NULL;
            } else if (temp == End) {
                // Delete last node
                End = temp->prev;
                End->next = NULL;
            } else {
                // Delete middle node
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }
            delete temp;
            productCount--;
            updateIDs(); // Update IDs across both structures
            cout << "Product '" << name << "' deleted successfully from linked list!\n";
            found = true;
            return;
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "Product '" << name << "' not found in either array or linked list.\n";
    }
}

// Create a new admin account
void createNewAdminAccount() {
    string username, password;
    bool usernameExists = false;

    // Prompt for username
    cout << "Enter new admin username: ";
    cin >> username;

    // Check if username already exists
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].username == username) {
            usernameExists = true;
            cout << "Error: Username '" << username << "' already exists. Please choose a different username.\n";
            return;
        }
    }

    // Check if account array is full
    if (accountCount >= MAX_ACCOUNTS) {
        cout << "Error: Maximum number of accounts reached. Cannot create new admin account.\n";
        return;
    }

    // Prompt for password
    cout << "Enter password for new admin: ";
    cin >> password;

    // Add new admin account
    accounts[accountCount] = {username, password, true};
    accountCount++;
    cout << "New admin account for '" << username << "' created successfully!\n";
}

// Insertion sort by name
void insertionSort(Product* arr, int n) {
    for (int i = 1; i < n; i++) {
        Product key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].name > key.name) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Selection sort by name
void selectionSort(Product* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].name < arr[minIdx].name) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Product temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

// Bubble sort by name
void bubbleSort(Product* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].name > arr[j + 1].name) {
                Product temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Sort all products and display
void sortAllProducts() {
    int sortChoice;
    cout << "\nSort Products Options:\n";
    cout << "1. Insertion Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Bubble Sort\n";
    cout << "Enter your choice (1-3): ";
    cin >> sortChoice;

    // Combine products into a temporary array
    Product tempArray[MAX_PRODUCTS * 2];
    int tempArrayCount = 0;
    combineProducts(tempArray, tempArrayCount);

    if (tempArrayCount == 0) {
        cout << "No products to sort.\n";
        return;
    }

    // Apply selected sorting algorithm
    if (sortChoice == 1) {
        insertionSort(tempArray, tempArrayCount);
        cout << "\nProducts sorted using Insertion Sort:\n";
    } else if (sortChoice == 2) {
        selectionSort(tempArray, tempArrayCount);
        cout << "\nProducts sorted using Selection Sort:\n";
    } else if (sortChoice == 3) {
        bubbleSort(tempArray, tempArrayCount);
        cout << "\nProducts sorted using Bubble Sort:\n";
    } else {
        cout << "Invalid choice!\n";
        return;
    }

    // Display sorted products
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
         << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";
    for (int i = 0; i < tempArrayCount; i++) {
        cout << setw(5) << tempArray[i].id << setw(20) << tempArray[i].name << setw(15) << tempArray[i].brand
             << setw(15) << tempArray[i].category << setw(10) << tempArray[i].price << setw(10) << tempArray[i].quantity
             << setw(10) << tempArray[i].unit << setw(20) << tempArray[i].dateTimeAdded << endl;
    }
}

// Linear search across both array and linked list
bool linearSearchAll(string name, Product& result) {
    // Search in array
    for (int i = 0; i < arrayCount; i++) {
        if (productArray[i].name == name) {
            result = productArray[i];
            return true;
        }
    }
    // Search in linked list
    Product* temp = start;
    while (temp != NULL) {
        if (temp->name == name) {
            result = *temp;
            return true;
        }
        temp = temp->next;
    }
    return false;
}

// Binary search across all products
bool binarySearchAll(string name, Product& result) {
    Product tempArray[MAX_PRODUCTS * 2];
    int tempArrayCount = 0;
    combineProducts(tempArray, tempArrayCount);

    insertionSort(tempArray, tempArrayCount);

    int left = 0, right = tempArrayCount - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (tempArray[mid].name == name) {
            result = tempArray[mid];
            return true;
        }
        if (tempArray[mid].name < name) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return false;
}

// Search product by name
void searchProductByName() {
    int searchChoice;
    string name;
    Product result;

    cout << "Enter product name to search: ";
    cin >> name;

    cout << "\nSearch Method Options:\n";
    cout << "1. Linear Search\n";
    cout << "2. Binary Search\n";
    cout << "Enter your choice (1-2): ";
    cin >> searchChoice;

    bool found = false;
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(15) << "Brand" << setw(15) << "Category"
         << setw(10) << "Price" << setw(10) << "Quantity" << setw(10) << "Unit" << setw(20) << "Date Added\n";

    if (searchChoice == 1) {
        found = linearSearchAll(name, result);
    } else if (searchChoice == 2) {
        found = binarySearchAll(name, result);
    } else {
        cout << "Invalid search method!\n";
        return;
    }

    if (found) {
        cout << setw(5) << result.id << setw(20) << result.name << setw(15) << result.brand
             << setw(15) << result.category << setw(10) << result.price << setw(10) << result.quantity
             << setw(10) << result.unit << setw(20) << result.dateTimeAdded << endl;
    } else {
        cout << "Product '" << name << "' not found.\n";
    }
}

// Placeholder for remaining menu functions
void displayLowStockProducts() { cout << "Display Low Stock Products - Not implemented\n"; }

// Authenticate admin user
bool authenticateAdmin() {
    string username, password;
    int attempts = 3; // Allow up to 3 login attempts

    while (attempts > 0) {
        cout << "\nEnter admin username: ";
        cin >> username;
        cout << "Enter admin password: ";
        cin >> password;

        // Check accounts array for matching username and password
        for (int i = 0; i < accountCount; i++) {
            if (accounts[i].username == username && accounts[i].password == password && accounts[i].isAdmin) {
                cout << "Login successful! Welcome, " << username << ".\n";
                return true;
            }
        }

        attempts--;
        cout << "Invalid username or password. " << attempts << " attempts remaining.\n";
    }

    cout << "Too many failed attempts. Access denied.\n";
    return false;
}

int main() {
    // Authenticate admin before showing menu
    cout << "Supermarket Management System - Admin Login\n";
    if (!authenticateAdmin()) {
        cout << "Program exiting due to failed authentication.\n";
        return 1; // Exit with error code
    }

    int choice;
    do {
        cout << "\nSupermarket Management System - Admin\n";
        cout << "1. Add Product\n";
        cout << "2. Display All Products\n";
        cout << "3. Search Product by Name\n";
        cout << "4. Update Product Quantity\n";
        cout << "5. Delete Product\n";
        cout << "6. Display Low Stock Products\n";
        cout << "7. Create New Admin Account\n";
        cout << "8. Sort All Products\n";
        cout << "9. Logout\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                displayAllProducts();
                break;
            case 3:
                searchProductByName();
                break;
            case 4:
                updateProductQuantity();
                break;
            case 5:
                deleteProduct();
                break;
            case 6:
                displayLowStockProducts();
                break;
            case 7:
                createNewAdminAccount();
                break;
            case 8:
                sortAllProducts();
                break;
            case 9:
                cout << "Logging out...\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 9);

    // Clean up linked list memory before exiting
    Product* current = start;
    while (current != NULL) {
        Product* next = current->next;
        delete current;
        current = next;
    }

    return 0;
}
