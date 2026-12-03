#include <iostream>
#include <string>

using namespace std;

const int MAX_PRODUCTS = 100;

struct Product {
    int id;
    string name;
    string category;
    float price;
    int quantity;
    string expiryDate; // Format: YYYY-MM-DD
};

// Linear Search to find a product's index by ID
int findIndexByID(Product inv[], int count, int targetID) {
    for (int i = 0; i < count; i++) {
        if (inv[i].id == targetID) {
            return i;
        }
    }
    return -1;
}

// 1. Add Product
void addProduct(Product inv[], int &count) {
    if (count >= MAX_PRODUCTS) {
        cout << "\nInventory is full!\n";
        return;
    }

    Product p;
    cout << "\nEnter Product ID: ";
    cin >> p.id;

    if (findIndexByID(inv, count, p.id) != -1) {
        cout << "Error: Product ID already exists.\n";
        return;
    }

    cin.ignore();
    cout << "Enter Product Name: ";
    getline(cin, p.name);

    cout << "Enter Category: ";
    getline(cin, p.category);

    cout << "Enter Price (Rs.): ";
    cin >> p.price;

    cout << "Enter Quantity: ";
    cin >> p.quantity;

    cout << "Enter Expiry Date (YYYY-MM-DD): ";
    cin >> p.expiryDate;

    inv[count] = p;
    count++;
    cout << "Product added successfully!\n";
}

// 2. Display All Products
void displayProducts(Product inv[], int count) {
    if (count == 0) {
        cout << "\nInventory is empty.\n";
        return;
    }

    cout << "\n--- PRODUCT INVENTORY ---\n";
    cout << "ID | Name | Category | Price (Rs.) | Quantity | Expiry Date\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        cout << inv[i].id << " | "
             << inv[i].name << " | "
             << inv[i].category << " | "
             << inv[i].price << " | "
             << inv[i].quantity << " | "
             << inv[i].expiryDate << endl;
    }
}

// 3. Update Product
void updateProduct(Product inv[], int count) {
    int id;
    cout << "\nEnter Product ID to update: ";
    cin >> id;

    int index = findIndexByID(inv, count, id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    cin.ignore();
    cout << "Enter New Product Name: ";
    getline(cin, inv[index].name);

    cout << "Enter New Category: ";
    getline(cin, inv[index].category);

    cout << "Enter New Price (Rs.): ";
    cin >> inv[index].price;

    cout << "Enter New Quantity: ";
    cin >> inv[index].quantity;

    cout << "Enter New Expiry Date (YYYY-MM-DD): ";
    cin >> inv[index].expiryDate;

    cout << "Product updated successfully!\n";
}

// 4. Delete Product
void deleteProduct(Product inv[], int &count) {
    int id;
    cout << "\nEnter Product ID to delete: ";
    cin >> id;

    int index = findIndexByID(inv, count, id);
    if (index == -1) {
        cout << "Product not found!\n";
        return;
    }

    // Shift elements left
    for (int i = index; i < count - 1; i++) {
        inv[i] = inv[i + 1];
    }
    count--;
    cout << "Product deleted successfully!\n";
}

// 5. Search Product (Linear Search)
void searchProduct(Product inv[], int count) {
    if (count == 0) {
        cout << "\nInventory is empty.\n";
        return;
    }

    int choice;
    cout << "\nSearch by:\n1. Product ID\n2. Product Name\nEnter choice: ";
    cin >> choice;

    if (choice == 1) {
        int targetID;
        cout << "Enter Product ID: ";
        cin >> targetID;

        int index = findIndexByID(inv, count, targetID);
        if (index != -1) {
            cout << "\nFound: " << inv[index].id << " | "
                 << inv[index].name << " | "
                 << inv[index].category << " | Rs."
                 << inv[index].price << " | Qty: "
                 << inv[index].quantity << " | Expiry: "
                 << inv[index].expiryDate << endl;
        } else {
            cout << "Product not found!\n";
        }
    } else if (choice == 2) {
        string targetName;
        cin.ignore();
        cout << "Enter Product Name: ";
        getline(cin, targetName);

        bool found = false;
        for (int i = 0; i < count; i++) {
            if (inv[i].name == targetName) {
                cout << "\nFound: " << inv[i].id << " | "
                     << inv[i].name << " | "
                     << inv[i].category << " | Rs."
                     << inv[i].price << " | Qty: "
                     << inv[i].quantity << " | Expiry: "
                     << inv[i].expiryDate << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Product not found!\n";
        }
    } else {
        cout << "Invalid choice!\n";
    }
}

// 6. Sort Products (Bubble Sort)
void sortProducts(Product inv[], int count) {
    if (count < 2) {
        cout << "\nNot enough products to sort.\n";
        return;
    }

    int sortChoice;
    cout << "\nSort by:\n1. Price\n2. Quantity\n3. Expiry Date\nEnter choice: ";
    cin >> sortChoice;

    if (sortChoice < 1 || sortChoice > 3) {
        cout << "Invalid choice!\n";
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            bool swapNeeded = false;

            if (sortChoice == 1 && inv[j].price > inv[j + 1].price) {
                swapNeeded = true;
            } else if (sortChoice == 2 && inv[j].quantity > inv[j + 1].quantity) {
                swapNeeded = true;
            } else if (sortChoice == 3 && inv[j].expiryDate > inv[j + 1].expiryDate) {
                swapNeeded = true;
            }

            if (swapNeeded) {
                Product temp = inv[j];
                inv[j] = inv[j + 1];
                inv[j + 1] = temp;
            }
        }
    }

    cout << "\nProducts sorted successfully!\n";
    displayProducts(inv, count);
}

int main() {
    Product inventory[MAX_PRODUCTS] = {
        {101, "Tata Salt", "Groceries", 28.0, 50, "2027-05-15"},
        {102, "Amul Butter", "Dairy", 58.0, 20, "2026-12-20"},
        {103, "Aashirvaad Atta", "Grains", 240.0, 35, "2027-02-10"}
    };
    int productCount = 3;
    int choice;

    do {
        cout << "\n=== SMART GROCERY INVENTORY SYSTEM ===\n";
        cout << "1. Add Product\n";
        cout << "2. Display All Products\n";
        cout << "3. Update Product\n";
        cout << "4. Delete Product\n";
        cout << "5. Search Product\n";
        cout << "6. Sort Products\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addProduct(inventory, productCount); break;
            case 2: displayProducts(inventory, productCount); break;
            case 3: updateProduct(inventory, productCount); break;
            case 4: deleteProduct(inventory, productCount); break;
            case 5: searchProduct(inventory, productCount); break;
            case 6: sortProducts(inventory, productCount); break;
            case 7: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
