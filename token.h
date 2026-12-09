#ifndef P2_TOKEN_H
#define P2_TOKEN_H


#include <iomanip>
#include <iostream>
#include <fstream>
using namespace std;


//Enumerate the tokenIDs
enum Token_ID {
    EOFtk = 1000,
    t1 = 1001,
    t2 = 1002,
    t3 = 1003,
    ERRtk = -1,
};


//Define what a token is
struct Token {
    Token_ID tokenID;        //ID number 1000 - 1003 or -1 for errors
    string tokenInstance;   //Token string literal
    int lineNumber;         //Line number that the token resides on
};


//Translate from tokenID to actual token name
inline string tokenType(const Token_ID ID_number) {
    switch (ID_number) {
    case EOFtk:
        return "EOFtk";
    case t1:
        return "t1 token";
    case t2:
        return "t2 token";
    case t3:
        return "t3 token";
    case ERRtk:
        return "ERRtk";
    default:
        return "NOOP";
    }
}


#endif //P2_TOKEN_H