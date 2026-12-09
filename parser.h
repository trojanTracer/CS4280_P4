#ifndef P3_PARSER_H
#define P3_PARSER_H


#include "node.h"


const int BEGINNING_LINE_NUMBER = 1;    //Programs start on line 1
const int PRINTING_WIDTH = 10;          //Used in printToken();
const int FILTER_CHECK = 3;             //There exist 3 filters to pass


TreeNode* S();
TreeNode* A();
TreeNode* B();
TreeNode* C();
TreeNode* D();
TreeNode* E();
TreeNode* F();
TreeNode* G();
TreeNode* H();
TreeNode* J();
TreeNode* K();
void error(string);
void getToken();
void printToken();
TreeNode* parser(FILE*);


#endif //P3_PARSER_H