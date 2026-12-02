#include <iostream>
using namespace std;

struct Product {
    int id, quantity;
    string name;
    float price;
    Product *next, *hashNext;
};

Product *head = NULL;
Product *hashTable[10] = {NULL};

int hashFunction(int id) {
    return id % 10;
}

// Add Product
void addProduct(int id, string name, float price, int qty) {
    Product *p = new Product{id, qty, name, price, NULL, NULL};

    p->next = head;
    head = p;

    int index = hashFunction(id);
    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "Product Added Successfully!\n";
}

// Search Product
void searchProduct(int id) {
    int index = hashFunction(id);
    Product *p = hashTable[index];

    while (p != NULL) {
        if (p->id == id) {
            cout << "ID: " << p->id
                 << "\nName: " << p->name
                 << "\nPrice: " << p->price
                 << "\nQuantity: " << p->quantity << endl;
            return;
        }
        p = p->hashNext;
    }
    cout << "Product Not Found!\n";
}

// Update Product
void updateProduct(int id) {
    int index = hashFunction(id);
    Product *p = hashTable[index];

    while (p != NULL) {
        if (p->id == id) {
            cout << "Enter new name, price and quantity: ";
            cin >> p->name >> p->price >> p->quantity;
            cout << "Product Updated!\n";
            return;
        }
        p = p->hashNext;
    }
    cout << "Product Not Found!\n";
}

// Remove Product
void removeProduct(int id) {
    Product *p = head, *prev = NULL;

    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        cout << "Product Not Found!\n";
        return;
    }

    if (prev == NULL)
        head = p->next;
    else
        prev->next = p->next;

    int index = hashFunction(id);
    Product *h = hashTable[index], *hp = NULL;

    while (h != p) {
        hp = h;
        h = h->hashNext;
    }

    if (hp == NULL)
        hashTable[index] = h->hashNext;
    else
        hp->hashNext = h->hashNext;

    delete p;
    cout << "Product Removed!\n";
}

// Display All Products
void displayProducts() {
    Product *p = head;

    if (p == NULL) {
        cout << "No Products Available!\n";
        return;
    }

    while (p != NULL) {
        cout << "\nID: " << p->id
             << " Name: " << p->name
             << " Price: " << p->price
             << " Quantity: " << p->quantity << endl;
        p = p->next;
    }
}

int main() {
    int choice, id, qty;
    string name;
    float price;

    do {
        cout << "\n--- E-Commerce Inventory System ---";
        cout << "\n1. Add Product";
        cout << "\n2. Update Product";
        cout << "\n3. Remove Product";
        cout << "\n4. Display Products";
        cout << "\n5. Search Product";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter ID, Name, Price, Quantity: ";
                cin >> id >> name >> price >> qty;
                addProduct(id, name, price, qty);
                break;

            case 2:
                cout << "Enter Product ID: ";
                cin >> id;
                updateProduct(id);
                break;

            case 3:
                cout << "Enter Product ID: ";
                cin >> id;
                removeProduct(id);
                break;

            case 4:
                displayProducts();
                break;

            case 5:
                cout << "Enter Product ID: ";
                cin >> id;
                searchProduct(id);
                break;

            case 6:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid Choice!";
        }
    } while (choice != 6);

    return 0;
}
