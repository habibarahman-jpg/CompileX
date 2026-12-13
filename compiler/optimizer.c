#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "optimizer.h"
#include "ir.h"

int isNumber(const char *value)
{
    char *end;
    strtod(value, &end);
    return value[0] != '\0' && *end == '\0';
}

void optimizeCode()
{
    char originalCode[MAX_IR][256];

    printf("\nStarting Code Optimization...\n");

    printf("\n--- Original Intermediate Code ---\n");

    for (int i = 0; i < irCount; i++)
    {
        strcpy(originalCode[i], intermediateCode[i]);
        printf("%s\n", originalCode[i]);
    }

    for (int i = 0; i < irCount; i++)
    {
        char target[256], left[256], operator[20], right[256];

        if (sscanf(intermediateCode[i],
                   "%255s = %255s %19s %255s",
                   target, left, operator, right) == 4)
        {
            if (isNumber(left) && isNumber(right))
            {
                double a = atof(left);
                double b = atof(right);
                double result;

                if (strcmp(operator, "+") == 0)
                    result = a + b;
                else if (strcmp(operator, "-") == 0)
                    result = a - b;
                else if (strcmp(operator, "*") == 0)
                    result = a * b;
                else if (strcmp(operator, "/") == 0 && b != 0)
                    result = a / b;
                else
                    continue;

                sprintf(intermediateCode[i], "%s = %.10g",
                        target, result);
            }

            else if (strcmp(operator, "+") == 0 &&
                     strcmp(right, "0") == 0)
            {
                sprintf(intermediateCode[i], "%s = %s",
                        target, left);
            }

            else if (strcmp(operator, "-") == 0 &&
                     strcmp(right, "0") == 0)
            {
                sprintf(intermediateCode[i], "%s = %s",
                        target, left);
            }

            else if (strcmp(operator, "*") == 0 &&
                     strcmp(right, "1") == 0)
            {
                sprintf(intermediateCode[i], "%s = %s",
                        target, left);
            }

            else if (strcmp(operator, "*") == 0 &&
                     strcmp(right, "0") == 0)
            {
                sprintf(intermediateCode[i], "%s = 0", target);
            }

            else if (strcmp(operator, "/") == 0 &&
                     strcmp(right, "1") == 0)
            {
                sprintf(intermediateCode[i], "%s = %s",
                        target, left);
            }
        }
    }

    printf("\n--- Optimized Intermediate Code ---\n");

    for (int i = 0; i < irCount; i++)
    {
        printf("%s\n", intermediateCode[i]);
    }

    printf("\nCode Optimization Completed!\n");
}