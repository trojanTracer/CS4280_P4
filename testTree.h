#ifndef P3_TESTTREE_H
#define P3_TESTTREE_H


#include "node.h"
#include "symbolTable.h"


bool traversePreOrder(TreeNode*, List*);
bool insert(const string&, List*);
bool verify(const string&, List*);
void error(int, const string&);


#endif //P3_TESTTREE_H