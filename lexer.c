#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"
#include "utils.h"

const char *keywords[] = {
    "int", "float", "char", "if", "else",
    "while", "for", "return", "void"
};

int keywordCount = 9;

int isKeyword(const char *str)
{
    for(int i = 0; i < keywordCount; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

TokenType identifyToken(const char *str)
{
    if(isKeyword(str))
        return KEYWORD;

    if(isdigit(str[0]))
        return NUMBER;

    if(isalpha(str[0]) || str[0] == '_')
        return IDENTIFIER;

    return UNKNOWN;
}

void printToken(FILE *output, TokenType type, const char *value)
{
    char *types[] = {
        "KEYWORD",
        "IDENTIFIER",
        "NUMBER",
        "OPERATOR",
        "SYMBOL",
        "UNKNOWN"
    };

    fprintf(output, "<%s , %s>\n", types[type], value);
}

void analyze(FILE *input, FILE *output)
{
    char ch;
    char buffer[MAX_TOKEN_LEN];
    int index = 0;

    while((ch = fgetc(input)) != EOF)
    {
        if(isDelimiter(ch))
            continue;

        // Identifier or Keyword
        if(isalpha(ch) || ch == '_')
        {
            buffer[index++] = ch;

            while(isalnum(ch = fgetc(input)) || ch == '_')
                buffer[index++] = ch;

            buffer[index] = '\0';
            index = 0;

            fseek(input, -1, SEEK_CUR);

            TokenType type = identifyToken(buffer);
            printToken(output, type, buffer);
        }

        // Number
        else if(isdigit(ch))
        {
            buffer[index++] = ch;

            while(isdigit(ch = fgetc(input)))
                buffer[index++] = ch;

            buffer[index] = '\0';
            index = 0;

            fseek(input, -1, SEEK_CUR);

            printToken(output, NUMBER, buffer);
        }

        // Operator
        else if(isOperator(ch))
        {
            buffer[0] = ch;
            buffer[1] = '\0';
            printToken(output, OPERATOR, buffer);
        }

        // Symbol
        else if(isSymbol(ch))
        {
            buffer[0] = ch;
            buffer[1] = '\0';
            printToken(output, SYMBOL, buffer);
        }

        // Unknown
        else
        {
            buffer[0] = ch;
            buffer[1] = '\0';
            printToken(output, UNKNOWN, buffer);
        }
    }
}