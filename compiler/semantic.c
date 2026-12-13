#include <stdio.h>
#include <string.h>
#include "semantic.h"

#define MAX_VARIABLES 100
#define MAX_NAME_LENGTH 256

char symbolTable[MAX_VARIABLES][MAX_NAME_LENGTH];
char typeTable[MAX_VARIABLES][MAX_NAME_LENGTH];

int variableCount = 0;
int semanticErrorFlag = 0;

void semanticReset()
{
    variableCount = 0;
    semanticErrorFlag = 0;
}

int semanticDeclare(const char *name, const char *type)
{
    for (int i = 0; i < variableCount; i++)
    {
        if (strcmp(symbolTable[i], name) == 0)
        {
            printf("Semantic Error: Variable '%s' is already declared.\n", name);
            semanticErrorFlag = 1;
            return 0;
        }
    }

    if (variableCount >= MAX_VARIABLES)
    {
        printf("Semantic Error: Symbol table is full.\n");
        semanticErrorFlag = 1;
        return 0;
    }

    strcpy(symbolTable[variableCount], name);
    strcpy(typeTable[variableCount], type);

    variableCount++;

    return 1;
}

int semanticIsDeclared(const char *name)
{
    for (int i = 0; i < variableCount; i++)
    {
        if (strcmp(symbolTable[i], name) == 0)
        {
            return 1;
        }
    }

    printf("Semantic Error: Variable '%s' is not declared.\n", name);
    semanticErrorFlag = 1;
    return 0;
}

void semanticPrintSymbolTable()
{
    printf("\n========== SYMBOL TABLE ==========\n\n");
    printf("%-15s %-15s\n", "Variable", "Data Type");
    printf("----------------------------------\n");

    for (int i = 0; i < variableCount; i++)
    {
        printf("%-15s %-15s\n",
               symbolTable[i],
               typeTable[i]);
    }
}