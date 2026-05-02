#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* Define constants */
#define MAXTOKENLEN 40
#define MAXRESERVED 6

typedef enum 
{ 
    /* book-keeping tokens */
    ENDFILE, ERROR,
    
    /* reserved words */
    IF, ELSE, INT, RETURN, VOID, WHILE,
    
    /* multicharacter tokens */
    ID, NUM,
    
    /* special symbols */
    PLUS, MINUS, TIMES, OVER, LT, LTE, GT, GTE, EQ, NEQ,
    ASSIGN, SEMI, COMMA, LPAREN, RPAREN, LBRACKET, RBRACKET,
    LBRACE, RBRACE
} TokenType;

extern FILE* source;  /* source code text file */
extern FILE* listing; /* listing output text file */
extern int lineno;    /* source line number for listing */

/**************************************************/
/***********   Syntax tree for parsing ************/
/**************************************************/

typedef enum {StmtK, ExpK} NodeKind;
typedef enum {IfK, RepeatK, AssignK, ReadK, WriteK} StmtKind;
typedef enum {OpK, ConstK, IdK} ExpKind;

/* ExpType is used for type checking */
typedef enum {Void, Integer, Boolean} ExpType;

#define MAXCHILDREN 3

typedef struct treeNode
{ 
    struct treeNode * child[MAXCHILDREN];
    struct treeNode * sibling;
    int lineno;
    NodeKind nodekind;
    union { StmtKind stmt; ExpKind exp;} kind;
    union { 
        TokenType op;
        int val;
        char * name; 
    } attr;
    ExpType type; /* for type checking of exps */
} TreeNode;

#endif