#include <stdio.h>
#include "parser.h"
#include "optimizer.h"
#include "codegen.h"
#include "tokens.h"

extern FILE *yyin;
extern int syntaxErrorFlag;
extern int semanticErrorFlag;
extern int yylex();
extern int showTokens;
extern int lexerLine;
extern void yyrestart(FILE *input_file);

int main()
{
    yyin = fopen("input.c", "r");

    if (yyin == NULL)
    {
        printf("Error: Could not open input.c\n");
        return 1;
    }

    printf("Welcome to CompileX!\n");

    printf("\n========== LEXICAL ANALYSIS ==========\n");

    int token;

    while ((token = yylex()) != 0)
    {
        /* Lexical output is displayed by lexer.l */
    }

    printf("\n========== SYNTAX AND SEMANTIC ANALYSIS ==========\n");

    rewind(yyin);
    yyrestart(yyin);

    showTokens = 0;
    lexerLine = 1;

    parseProgram();

    if (syntaxErrorFlag == 0 && semanticErrorFlag == 0)
    {
        printf("\n========== CODE OPTIMIZATION ==========\n");
        optimizeCode();

        printf("\n========== CODE GENERATION ==========\n");
        generateTargetCode();
    }

    fclose(yyin);

    return 0;
}