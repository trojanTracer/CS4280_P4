#include "scanner.h"


//Numeric Driver Table representing the Deterministic Finite State Automaton for this language
int table[TABLE_ROWS][TABLE_COLS] = {
    {1, -1, 3, 5, 1000, 0, -1},
    {-1, 2, -1, -1, -1, -1, -1},
    {1001, 2, 1001, 1001, 1001, 1001, -1},
    {-1, 4, 3, -1, -1, -1, -1},
    {1002, 4, 1002, 1002, 1002, 1002, -1},
    {1003, 1003, 1003, 1003, 1003, 1003, -1}
};


/*
 * Takes the file pointer, first character of the next token, and the line number as arguments
 * Iterates through the file using the Numeric Driver Table as a guide to create a token
 * Returns a valid token to caller
 */
Token scanner(FILE* &fileptr, int &fileCharacter3, int &lineNum) {
    int state = STARTING_STATE;
    int nextState;
    string str;


    while (true) {
        nextState = table[state][mapToColumn(fileCharacter3)];
        if (nextState == ERROR_STATE) {
            if (!isspace(fileCharacter3) && fileCharacter3 != EOF)
                str += fileCharacter3;
            errorHandler(str, lineNum);
            fclose(fileptr);
            exit(1);
        }
        if (nextState >= FINAL_STATE_LOWER_BOUND)
            return {static_cast<Token_ID>(nextState), str, lineNum};
        state = nextState;

        //Add to the string but skip whitespace characters
        if (!isspace(fileCharacter3))
            str += static_cast<char>(fileCharacter3);
        fileCharacter3 = fgetc(fileptr);
    }
}


/*
 * Function to print error messages
 */
void errorHandler(const string str,const int lineNumber) {
    cout << "SCANNER ERROR!" << endl;
    cout << '\'' << str << '\'' << " is not a valid token on line " << lineNumber << endl;
    cout << "Terminating Program..." << endl;
}


/*
 * Takes an individual file character as input and returns the column number representing that character
 * in the numeric driver table
 * Default is column 6 to always draw an error (invalid token, invalid char, etc.)
 */
int mapToColumn(const int inputCharacter) {
    if (inputCharacter == DBLQUOTE_CHARACTER || inputCharacter == HASHTAGE_CHARACTER)
        return 0;
    if (isdigit(inputCharacter))
        return 1;
    if (isalpha(inputCharacter))
        return 2;
    if (inputCharacter >= VALID_CHARACTERS_LOWER_BOUND && inputCharacter <= VALID_CHARACTERS_UPPER_BOUND)
        return 3;
    if (inputCharacter == EOF)
        return 4;
    if (isspace(inputCharacter))
        return 5;
    return 6;
}
