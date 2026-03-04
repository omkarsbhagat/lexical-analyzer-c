#include <stdio.h>
#include "lexer.h"

int main()
{
    FILE *input = fopen("input.c", "r");
    FILE *output = fopen("output.txt", "w");

    if(input == NULL || output == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    analyze(input, output);

    fclose(input);
    fclose(output);

    printf("Tokens written to output.txt successfully\n");

    return 0;
}