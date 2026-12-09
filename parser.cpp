#include "parser.h"
#include "scanner.h"
#include <iomanip>


//Global variables that are used throughout the parser file
Token tk;
FILE* fileptr;
int fileCharacter;
int currentLineNumber = BEGINNING_LINE_NUMBER;


/*
 * Passes the file by reference to parse the file
 * This is the beginning function of the parser
 * A successful parse ends when the last token is the EOFtk
 * Returns the binary tree root to the caller
 */
TreeNode* parser(FILE* inputFile) {
    fileptr = inputFile;
    TreeNode* root;


    //Grab first character from file
    fileCharacter = fgetc(fileptr);


    //Get the first token from the input file
    getToken();
    root = S();
    if (tk.tokenID == EOFtk)
        cout << "File parsed Successfully!" << endl;
    else
        error("EOFtk");

    return root;
}


/*
 * Creates, returns, and assigns its label value to a new TreeNode
 */
TreeNode* getNode(const string& label) {
    auto* node = new TreeNode();
    node->label = label;
    return node;
}


/*
 * ---Generic form of each Non-Terminal Function---
 * Creates and returns pointer to a new node of the binary tree
 * Matches tokens of the specified grammar to manage program flow and assign children
 * For errors the newly created node is deleted, an error generated, and nullptr is returned
 */
TreeNode* S() {
    //Create a new node with label S (parent node)
    TreeNode* node = getNode("S");

    //Predicts the path given the token lookahead
    if (tk.tokenInstance[0] == '$' || tk.tokenInstance[0] == '*' || tk.tokenInstance[0] == '-'
        || tk.tokenInstance[0] == '%' || tk.tokenInstance[0] == '&') {
        node->child1 = A();     //Process A
        node->child2 = K();     //Process K
        if (tk.tokenInstance[0] == '\'') {
            node->child3 = getNode("\'");   //Save token onto binary tree (leaf node)
            getToken();         //Get a new token
            return node;
        }

        //Parser error if next token isn't "\'"
        delete node;
        error("\'");
    }

    //Parser error if next token isn't "$ | * | - | % | &"
    else {
        delete node;
        error("$ | * | - | % | &");
    }

    return nullptr;
}


TreeNode* A() {
    TreeNode* node = getNode("A");
    if (tk.tokenInstance[0] == '$' || tk.tokenInstance[0] == '*') {
        node->child1 = B();
        return node;
    }

    if (tk.tokenInstance[0] == '-') {
        node->child1 = C();
        return node;
    }

    if (tk.tokenInstance[0] == '%' || tk.tokenInstance[0] == '&') {
        node->child1 = G();
        node->child2 = H();
        node->child3 = F();
        node->child4 = J();
        if (tk.tokenInstance[0] == '\'') {
            node->child5 = getNode("\'");
            getToken();
            node->child6 = S();
            return node;
        }
        delete node;
        error("\'");
    }

    else {
        delete node;
        error("$ | * | - | % | &");
    }

    return nullptr;
}


TreeNode* B() {
    TreeNode* node = getNode("B");
    if (tk.tokenInstance[0] == '$') {
        node->child1 = getNode("$");
        getToken();
        if (tk.tokenID == t1) {
            node->child2 = getNode(tk.tokenInstance);
            getToken();
            return node;
        }
        delete node;
        error("t1 token");
    }

    else if (tk.tokenInstance[0] == '*') {
        node->child1 = getNode("*");
        getToken();
        if (tk.tokenID == t1) {
            node->child2 = getNode(tk.tokenInstance);
            getToken();
            return node;
        }

        delete node;
        error("t1 token");
    }

    else {
        delete node;
        error("$ | *");
    }

    return nullptr;
}


TreeNode* C() {
    TreeNode* node = getNode("C");
    if (tk.tokenInstance[0] == '-') {
        node->child1 = getNode("-");
        getToken();
        if (tk.tokenID == t1) {
            node->child2 = getNode(tk.tokenInstance);
            getToken();
            node->child3 = J();
            return node;
        }

        delete node;
        error("t1 token");
    }

    else {
        delete node;
        error("-");
    }

    return nullptr;
}


TreeNode* D() {
    TreeNode* node = getNode("D");
    if (tk.tokenInstance[0] == '(' || tk.tokenInstance[0] == ')') {
        node->child1 = E();
        if (tk.tokenID == t1 || tk.tokenID == t2) {
            node->child2 = H();
            node->child3 = D();
            return node;
        }

        delete node;
        error("t1 token | t2 token");
    }

    else {
        //D is nullable
        node->child1 = getNode("empty");
        return node;
    }

    return nullptr;
}


TreeNode* E() {
    TreeNode* node = getNode("E");
    if (tk.tokenInstance[0] == '(') {
        node->child1 = getNode("(");
        getToken();
        return node;
    }

    if (tk.tokenInstance[0] == ')') {
        node->child1 = getNode(")");
        getToken();
        return node;
    }

    delete node;
    error("( | )");

    return nullptr;
}


TreeNode* F() {
    TreeNode* node = getNode("F");
    if (tk.tokenInstance[0] == ',') {
        node->child1 = getNode(",");
        getToken();
        return node;
    }

    if (tk.tokenInstance[0] == '.') {
        node->child1 = getNode(".");
        getToken();
        return node;
    }

    if (tk.tokenInstance[0] == '+') {
        node->child1 = getNode("+");
        getToken();
        return node;
    }

    delete node;
    error(", | . | +");

    return nullptr;
}


TreeNode* G() {
    TreeNode* node = getNode("G");
    if (tk.tokenInstance[0] == '%') {
        node->child1 = getNode("%");
        getToken();
        return node;
    }

    if (tk.tokenInstance[0] == '&') {
        node->child1 = getNode("&");
        getToken();
        return node;
    }

    delete node;
    error("% | &");

    return nullptr;
}


TreeNode* H() {
    TreeNode* node = getNode("H");
    if (tk.tokenID == t1 || tk.tokenID == t2) {
        node->child1 = getNode(tk.tokenInstance);
        getToken();
        return node;
    }

    delete node;
    error("t1 token | t2 token");

    return nullptr;
}


TreeNode* J() {
    TreeNode* node = getNode("J");
    if (tk.tokenInstance[0] == '\'') {
        node->child1 = getNode("\'");
        getToken();
        node->child2 = H();
        node->child3 = D();
        return node;
    }

    delete node;
    error("\'");

    return nullptr;
}


TreeNode* K() {
    TreeNode* node = getNode("K");
    if (tk.tokenInstance[0] == '$' || tk.tokenInstance[0] == '*' || tk.tokenInstance[0] == '-'
        || tk.tokenInstance[0] == '%' || tk.tokenInstance[0] == '&') {
        node->child1 = S();
        node->child2 = K();
        return node;
    }

    //K is nullable
    node->child1 = getNode("empty");
    return node;
}


/*
 * An error occurred while parsing
 * Print the unexpected token and the line number it exists on
 * Print what token is expected at this stage of the program
 * Terminate the program
 */
void error(string str) {
    cout << "ERROR:\tUnexpected Token" << endl;
    if (tk.tokenID == EOFtk)
        cout << "Token:\t" << "EOFtk" << endl;
    else
        cout << "Token:\t" << tk.tokenInstance << endl;
    cout << "Line#:\t" << currentLineNumber << endl;
    cout << "Did you mean? \t" << str << endl;
    cout << endl << "Terminating Program..." << endl;
    exit(1);
}


/*
 * Gets the next token from the fileptr
 * Skips useless things such as whitespace and comment blocks
 * Makes a call to scanner to return a valid token
 */
void getToken() {
    int filters;


    /*
     * Preprocessing filters
     */
    do {
        filters = 0;
        //Count line numbers
        if (fileCharacter != '\n')
            filters++;
        else {
            while (fileCharacter == '\n') {
                currentLineNumber++;
                fileCharacter = fgetc(fileptr);
            }
        }

        //Ignore any whitespace between tokens
        if (!isspace(fileCharacter))
            filters++;
        else {
            while (isspace(fileCharacter))
                fileCharacter = fgetc(fileptr);
        }

        //Skip a comment block such as ! ______ !
        if (fileCharacter != '!')
            filters++;
        else if (fileCharacter == '!') {
            while (true) {
                fileCharacter = fgetc(fileptr);
                if (fileCharacter == '!')
                    break;
            }
            //Grab the next character
            fileCharacter = fgetc(fileptr);
        }
    }
    while (filters != FILTER_CHECK);


    /*
     * Grab a valid token from file
     * Pass file, character, and line number as reference so they are updated
     */
    tk = scanner(fileptr, fileCharacter, currentLineNumber);
    // printToken();
}


/*
 * Prints a token for easy debugging
 */
void printToken() {
    if (tk.tokenID == EOFtk)
        cout << "EOFtk" << endl;
    else
        cout << left << setw(10) << "Token:" << setw(15) << tk.tokenInstance << endl;
}