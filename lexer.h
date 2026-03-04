#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define MAX_TOKEN_LEN 100

typedef enum {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    SYMBOL,
    UNKNOWN
} TokenType;

void analyze(FILE *input, FILE *output);
int isKeyword(const char *str);
TokenType identifyToken(const char *str);
void printToken(FILE *output, TokenType type, const char *value);

#endif