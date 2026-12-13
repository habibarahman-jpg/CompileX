#include <stdio.h>
#include <string.h>
#include "ir.h"

int tempCount = 0;
char tempNames[100][20];

char intermediateCode[MAX_IR][256];
int irCount = 0;

void resetIntermediateCode()
{
    tempCount = 0;
    irCount = 0;
}

void saveInstruction(const char *instruction)
{
    if (irCount < MAX_IR)
    {
        strcpy(intermediateCode[irCount], instruction);
        irCount++;
    }
}

char *generateBinaryCode(char *left, char *operator, char *right)
{
    if (tempCount >= 100)
        return "ERROR";

    sprintf(tempNames[tempCount], "t%d", tempCount + 1);

    char instruction[256];

    sprintf(instruction, "%s = %s %s %s",
            tempNames[tempCount], left, operator, right);

    printf("%s\n", instruction);
    saveInstruction(instruction);

    return tempNames[tempCount++];
}

void generateAssignmentCode(char *target, char *value)
{
    char instruction[256];

    sprintf(instruction, "%s = %s", target, value);

    printf("%s\n", instruction);
    saveInstruction(instruction);
}