#include "testTree.h"
#include "token.h"


/*
 * Takes the binary tree root and symbol table as input
 * Traverse the binary tree in pre-order and fill symbol table
 * Returns true if an error occurred
 * Returns false if no error occurred
 * Errors are propagated upward so cleanup of variables can occur
 */
bool traversePreOrder(TreeNode* rootPtr, List* table) {
    //No tree or child exists
    if (rootPtr == nullptr)
        return false;

    //Variable declaration
    if (rootPtr->child1 != nullptr && rootPtr->child1->label == "$") {
        if (!insert(rootPtr->child2->label, table))
            return true;
    }

    //Variable has been encountered
    if (rootPtr->label[0] == '#' || rootPtr->label[0] == '\"')
        if (!verify(rootPtr->label, table)) {
            error(2, rootPtr->label);
            return true;
        }

    //Filter through children
    if (traversePreOrder(rootPtr->child1, table))
        return true;
    if (traversePreOrder(rootPtr->child2, table))
        return true;
    if (traversePreOrder(rootPtr->child3, table))
        return true;
    if (traversePreOrder(rootPtr->child4, table))
        return true;
    if (traversePreOrder(rootPtr->child5, table))
        return true;
    if (traversePreOrder(rootPtr->child6, table))
        return true;

    return false;
}


/*
 * Inserts a new symbol into the table
 * Returns true for successful insertion
 * Returns false for unsuccessful insertion
 */
bool insert(const string& str, List* table) {
    //Verify symbol is not in table
    if (verify(str, table)) {
        error(1, str);
        return false;
    }

    //Find end of the table then insert new symbol
    List* newNode = new List();
    while (table->next != nullptr)
        table = table->next;

    newNode->symbol = str;
    newNode->next = nullptr;
    table->next = newNode;

    return true;
}


/*
 * Display the two types of error messages
 */
void error(int code, const string& symbol) {
    if (code == 1) {
        cout << "ERROR: Duplicate Symbol" << endl;
        cout << symbol << " has already been declared" << endl;
    }
    else if (code == 2) {
        cout << "ERROR: Undeclared Symbol" << endl;
        cout << symbol << " has not been declared" << endl;
    }
}


/*
 * Navigate through table to find if duplicate symbol exists
 * Returns true if string is already in the table
 * Returns false if the string is not in the table
 */
bool verify(const string& str, List* head) {
    List* curr = head;
    while (curr->next != nullptr) {
        curr = curr->next;

        if (curr->symbol == str)
            return true;
    }

    return false;
}