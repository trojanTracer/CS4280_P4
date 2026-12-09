#include "parser.cpp"
#include "testTree.h"
#include "symbolTable.h"
#include <fstream>


/*
 *Function Prototypes
 */
bool validateInputData(FILE*);
void destroyTree(const TreeNode*);
void semantics(TreeNode*);
void deleteSymbolTable(List*);
void printSymbolTable(List*);


int main(int argc, char* argv[]) {
    const int COMMAND_LINE_CHECK = 2;
    const int COMMAND_LINE_ARGUMENT_ACCESS = 1;
    string outputFileName, defaultFileName = "inputFile";
    int inputCharacter;
    ifstream inputFile;
    FILE* processFile;
    TreeNode* binaryTree;


    /*
     *Process the command line arguments
     */
    //Only one argument provided
    if (argc < COMMAND_LINE_CHECK) {
        //Create a temporary file to put all text from keyboard or file into it
        ofstream outputFile;
        outputFile.open(defaultFileName, ios::trunc);
        if (!outputFile.is_open()) {
            cout << defaultFileName << " couldn't be opened!" << endl;
            cout << endl << "Terminating Program..." << endl;
            return 1;
        }

        while (true) {
            inputCharacter = fgetc(stdin);
            if (inputCharacter == EOF)
                break;
            outputFile << static_cast<char>(inputCharacter);
        }
        outputFile.close();
    }

    //Two arguments provided
    else if (argc == COMMAND_LINE_CHECK) {
        //Check if file from command line exists and can open
        defaultFileName = argv[COMMAND_LINE_ARGUMENT_ACCESS];
        inputFile.open(defaultFileName, ios::in);
        if (!inputFile.is_open()) {
            cout << defaultFileName << " couldn't be opened!" << endl;
            cout << "Usage2: ./P0 [fileName]" << endl;
            cout << endl << "Terminating Program..." << endl;
            return 1;
        }
        inputFile.close();
    }

    //Invocation error occurred
    else {
        cout << "Error: Improper usage!" << endl;
        cout << "Usage1: ./P0" << endl;
        cout << "Usage2: ./P0 [fileName]" << endl;
        cout << "Usage3: ./P0 < [fileName]" << endl;
        cout << endl << "Terminating Program..." << endl;
        return 1;
    }


    /*
     * Validate that file is non-empty
     */
    processFile = fopen(defaultFileName.c_str(), "r");
    if (!processFile) {
        cout << defaultFileName << " couldn't be opened!" << endl;
        cout << endl << "Terminating Program..." << endl;
        fclose(processFile);
        return 1;
    }
    cout << endl << "Checking if file is non-empty...";
    if (!validateInputData(processFile)) {
        cout << endl << "Terminating Program..." << endl;
        fclose(processFile);
        return 1;
    }
    fclose(processFile);


    /*
     * Process the file and create the binary tree
     */
    processFile = fopen(defaultFileName.c_str(), "r");
    if (!processFile) {
        cout << defaultFileName << " couldn't be opened!" << endl;
        cout << endl << "Terminating Program..." << endl;
        fclose(processFile);
        return 1;
    }
    binaryTree = parser(processFile);


    /*
     * Verify the semantics of the program
     */
    cout << endl;
    semantics(binaryTree);


    /*
     * End of Program
     * Un-allocate memory
     */
    cout << endl;
    destroyTree(binaryTree);
    fclose(processFile);
    return 0;
}


/*
 * Check the semantics of a program using the created binary tree
 * Traverse the binary tree to create table, print table if no errors occurred, then delete table
 */
void semantics(TreeNode* binaryTree) {
    bool errorDetected = false;

    List* symbolTable = new List();
    symbolTable->symbol = "Symbol Table";
    symbolTable->next = nullptr;

    //Traverse tree and fill symbol table
    errorDetected = traversePreOrder(binaryTree, symbolTable);

    if (!errorDetected)
        printSymbolTable(symbolTable);

    //Delete the symbol table
    deleteSymbolTable(symbolTable);
}


/*
 * Prints an entire symbol table
 */
void printSymbolTable(List* symbolTable) {
    List* curr = symbolTable;
    while (curr) {
        cout << curr->symbol << endl;
        curr = curr->next;
    }
}


/*
 * Deletes an entire symbol table
 */
void deleteSymbolTable(List* head) {
    List* curr = head;

    while (curr != nullptr) {
        const List* temp = curr;
        curr = curr->next;
        delete temp;
    }
}


/*
 * Validates that file is non-empty
 * Returns true for non-empty and false for empty file
 */
bool validateInputData(FILE* file) {
    int fileCharacter2 = fgetc(file);

    if (fileCharacter2 == EOF) {
        cout << "File is empty" << endl;
        return false;
    }

    cout << "Check complete" << endl << endl;
    return true;
}


/*
 *Recursively deletes an entire binary tree
 */
void destroyTree(const TreeNode* nodePtr) {
    if (!nodePtr)
        return;

    //Filter through each child node
    destroyTree(nodePtr->child1);
    destroyTree(nodePtr->child2);
    destroyTree(nodePtr->child3);
    destroyTree(nodePtr->child4);
    destroyTree(nodePtr->child5);
    destroyTree(nodePtr->child6);

    delete nodePtr;
}
