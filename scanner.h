#ifndef P2_SCANNER_H
#define P2_SCANNER_H


#include "token.h"


const int TABLE_ROWS = 6;
const int TABLE_COLS = 7;
const int VALID_CHARACTERS_LOWER_BOUND = 36;
const int VALID_CHARACTERS_UPPER_BOUND = 47;
const int DBLQUOTE_CHARACTER = 34;
const int HASHTAGE_CHARACTER = 35;
const int ERROR_STATE = -1;
const int FINAL_STATE_LOWER_BOUND = 1000;
const int STARTING_STATE = 0;


Token scanner(FILE* &, int &, int &);
void errorHandler(string, int);
int mapToColumn(int);


#endif //P2_SCANNER_H