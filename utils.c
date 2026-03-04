#include "utils.h"

int isOperator(char ch)
{
    char operators[] = "+-*/=%<>!";
    for(int i = 0; operators[i] != '\0'; i++)
    {
        if(ch == operators[i])
            return 1;
    }
    return 0;
}

int isSymbol(char ch)
{
    char symbols[] = "();{},";
    for(int i = 0; symbols[i] != '\0'; i++)
    {
        if(ch == symbols[i])
            return 1;
    }
    return 0;
}

int isDelimiter(char ch)
{
    return (ch == ' ' || ch == '\n' || ch == '\t');
}