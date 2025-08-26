// COMSC-210 | Lab 2 | Andrew Tai
// IDE used: VS Code

/*
This was a homework assignment for the end of COMSC-165. The program lets a user interact with the console to create and edit a linked list.
It doesn't follow this class's coding convetions. Please don't hurt me!
*/


// Andrew Tai
// June 17 2025
// Assignment 9: implement simple linked list

#include <iostream>

using namespace std;

// Structure for nodes
struct Entry {
    int number;
    Entry* next;
};

// Function prototypes
void insertEntry(int, Entry* &);
void deleteEntry(int, Entry* &);
void searchEntry(int, Entry*);
void printList(Entry*);


// -------------
// Main
// -------------

int main () {

    // Initialize head
    Entry* head = nullptr;

    // User menu
    cout << "Operations: 1) Insert a number 2) Delete a number 3) Search for a number 4) Print the list 5) Exit" << endl;
    int choice, number;
    do {
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: // Insert a number
                cout << "Enter a number to insert: ";
                cin >> number;
                insertEntry(number, head);
                break;
            case 2: // Delete a number
                cout << "Enter a number to delete: ";
                cin >> number;
                deleteEntry(number, head);
                break;
            case 3: // Search for a number
                cout << "Enter a number to search for: ";
                cin >> number;
                searchEntry(number, head);
                break;
            case 4: // Print the list
                printList(head);
                break;
            case 5: // Exit
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 5);

    return 0;
}


// -------------
// Programmer functions
// -------------

// Add a number (sorted)
void insertEntry(int newVal, Entry* &head) {

    Entry *newEntry;                    // To store new entry
    Entry *nodePtr;                     // To traverse the list
    Entry *previousNode = nullptr;      // To keep track of the previous node

    // Create the new node
    newEntry = new Entry;
    newEntry->number = newVal;
    newEntry->next = nullptr;

    if (head == nullptr) // If list is empty, set head to new entry
    {
        head = newEntry;
        return; 
    }
    else  // Otherwise, traverse the list to find the correct position
    {

        // Initialize
        nodePtr = head;             // Traversing; start at head
        previousNode = nullptr;     // Previous node; start at nullptr

        // Traverse the list
        while (nodePtr != nullptr && nodePtr->number < newVal) {
            previousNode = nodePtr;  // Save previous node
            nodePtr = nodePtr->next;  // Move to next node
        }

        // Check for duplicate
        if (nodePtr != nullptr && nodePtr->number == newVal) {
            cout << "Duplicate number. " << endl;
            delete newEntry;    // Clean up the new entry
            return;
        }

        // Insert new entry
        if (previousNode == nullptr) { // newEntry is first in the list
            head = newEntry;
            newEntry->next = nodePtr;
        }
        else {       // Insert in the middle or end
            previousNode->next = newEntry;
            newEntry->next = nodePtr;
        }

    }
    return;

}

// Delete a number
void deleteEntry(int delVal, Entry* &head) {


    // If list is empty, return
    if (head == nullptr) {
        cout << "List is empty." << endl;
        return;
    }
    
    // Initialize
    Entry *nodePtr = head;             // Traversing; start at head
    Entry *previousNode = nullptr;     // Previous node; start at nullptr

    // Traverse the list
    while (nodePtr != nullptr && nodePtr->number != delVal) {
        previousNode = nodePtr;  // Save previous node
        nodePtr = nodePtr->next;  // Move to next node
    }

    // If not found, return
    if (nodePtr == nullptr) {
        cout << "Number " << delVal << " not in list." << endl;
        return;
    }

    // If found, delete the node
    if (previousNode == nullptr) { // Deleting the head
        head = nodePtr->next;
    }
    else {
        previousNode->next = nodePtr->next;
    }

    delete nodePtr;
    cout << "Number " << delVal << " deleted." << endl;
}


// Search for a number
void searchEntry(int searchVal, Entry* head) {

    Entry* nodePtr = head;  // Start at head

    // Traverse the list
    while (nodePtr != nullptr) {
        if (nodePtr->number == searchVal) {  // If found
            cout << "Number " << searchVal << " is in the list." << endl;
            return;
        }
        nodePtr = nodePtr->next;  // Move to next node
    }
    cout << "Number " << searchVal << " is not in the list." << endl;
}


// Print the list
void printList(Entry* head) {
    if (head == nullptr) {
        cout << "List is empty." << endl;
        return;
    }

    Entry* nodePtr = head;  // Start at head
    
    // Traverse the list
    while (nodePtr != nullptr) {
        cout << nodePtr->number << " ";
        nodePtr = nodePtr->next;  // Move to next node
    }
    cout << endl;
}