#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Node {
    int bookID;
    string title;
    string author;
    Node* next;
};

struct TreeNode {
    int bookID;
    string title;
    string author;
    TreeNode* left;
    TreeNode* right;
};

Node* head = nullptr;
TreeNode* root = nullptr;

// Linked List Insert (with duplicate check)
void insertBookList(int id, string title, string author) {
    Node* temp = head;
    while (temp) {
        if (temp->bookID == id) {
            cout << "Book with ID " << id << " already exists in list.\n";
            return;
        }
        temp = temp->next;
    }
    Node* newNode = new Node{ id, title, author, nullptr };
    if (!head) {
        head = newNode;
    }
    else {
        temp = head;
        while (temp->next) temp = temp->next;
        temp->next = newNode;
    }
}

// BST Insert (with duplicate check)
TreeNode* insertBookTree(TreeNode* root, int id, string title, string author) {
    if (!root) return new TreeNode{ id, title, author, nullptr, nullptr };
    if (id < root->bookID)
        root->left = insertBookTree(root->left, id, title, author);
    else if (id > root->bookID)
        root->right = insertBookTree(root->right, id, title, author);
    else
        cout << "Book with ID " << id << " already exists in tree.\n";
    return root;
}

// BST Search
TreeNode* searchBookTree(TreeNode* root, int id) {
    if (!root || root->bookID == id) return root;
    if (id < root->bookID) return searchBookTree(root->left, id);
    return searchBookTree(root->right, id);
}

// Display Linked List
void displayBooksList() {
    if (!head) {
        cout << "Library is empty\n";
        return;
    }
    cout << "\nLibrary Books (Linked List):\n";
    Node* temp = head;
    while (temp) {
        cout << "ID: " << temp->bookID << ", Title: " << temp->title
            << ", Author: " << temp->author << endl;
        temp = temp->next;
    }
}

// Inorder Traversal of BST
void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << "ID: " << root->bookID << ", Title: " << root->title
        << ", Author: " << root->author << endl;
    inorder(root->right);
}

// Free memory
void freeList(Node* head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
void freeTree(TreeNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Safe integer input
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            return value;
        }
    }
}

int main() {
    int choice, id;
    string title, author;

    do {
        cout << "\n=== Library Management System ===\n";
        cout << "1. Add book\n";
        cout << "2. Display books (Linked List)\n";
        cout << "3. Display books (BST Inorder)\n";
        cout << "4. Search book (BST)\n";
        cout << "0. Exit\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            id = readInt("Enter book id: ");
            cin.ignore();
            cout << "Enter title: ";
            getline(cin, title);
            cout << "Enter author: ";
            getline(cin, author);
            insertBookList(id, title, author);
            root = insertBookTree(root, id, title, author);
            break;
        case 2:
            displayBooksList();
            break;
        case 3:
            if (!root)
                cout << "Library is empty.\n";
            else {
                cout << "\nBooks (BST Inorder Traversal):\n";
                inorder(root);
            }
            break;
        case 4:
            id = readInt("Enter book id to search: ");
            {
                TreeNode* found = searchBookTree(root, id);
                if (found)
                    cout << "Book found: " << found->title << " by " << found->author << endl;
                else
                    cout << "Book not found.\n";
            }
            break;
        case 0:
            cout << "Exiting...\n";
            freeList(head);
            freeTree(root);
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}
