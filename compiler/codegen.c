#include <stdio.h>
#include <string.h>
#include "codegen.h"
#include "ir.h"

void generateTargetCode()
{
    printf("\nStarting Code Generation...\n");

    printf("\n--- Generated Assembly Code ---\n");

    for (int i = 0; i < irCount; i++)
    {
        char target[256];
        char left[256];
        char operator[20];
        char right[256];

        int parts = sscanf(intermediateCode[i],
                           "%255s = %255s %19s %255s",
                           target, left, operator, right);

        if (parts == 4)
        {
            printf("MOV R1, %s\n", left);
            printf("MOV R2, %s\n", right);

            if (strcmp(operator, "+") == 0)
                printf("ADD R1, R2\n");
            else if (strcmp(operator, "-") == 0)
                printf("SUB R1, R2\n");
            else if (strcmp(operator, "*") == 0)
                printf("MUL R1, R2\n");
            else if (strcmp(operator, "/") == 0)
                printf("DIV R1, R2\n");

            printf("MOV %s, R1\n", target);
        }
        else if (parts == 2)
        {
            printf("MOV R1, %s\n", left);
            printf("MOV %s, R1\n", target);
        }
        else
        {
            printf("Invalid intermediate instruction: %s\n",
                   intermediateCode[i]);
        }
    }

    printf("\nCode Generation Completed!\n");
}