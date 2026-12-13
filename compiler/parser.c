#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "tokens.h"
#include "semantic.h"
#include "ir.h"

extern int yylex();

int currentToken;
int syntaxErrorFlag = 0;

char valuePool[500][256];
int valueCount = 0;

void nextToken()
{
    currentToken = yylex();
}

void syntaxError()
{
    printf("Syntax Error near: %s\n", tokenText);
    syntaxErrorFlag = 1;
}

char *saveValue(const char *value)
{
    if (valueCount >= 500)
        return "ERROR";

    strcpy(valuePool[valueCount], value);
    return valuePool[valueCount++];
}

char *parseExpression();
char *parseTerm();
char *parseFactor();

char *parseFactor()
{
    if (currentToken == TOKEN_IDENTIFIER)
    {
        semanticIsDeclared(tokenText);

        char *value = saveValue(tokenText);
        nextToken();

        return value;
    }

    else if (currentToken == TOKEN_NUMBER)
    {
        char *value = saveValue(tokenText);
        nextToken();

        return value;
    }

    else if (currentToken == TOKEN_LPAREN)
    {
        nextToken();

        char *value = parseExpression();

        if (currentToken == TOKEN_RPAREN)
            nextToken();
        else
            syntaxError();

        return value;
    }

    syntaxError();
    return "ERROR";
}

char *parseTerm()
{
    char *left = parseFactor();

    while (currentToken == TOKEN_OPERATOR &&
           (tokenText[0] == '*' || tokenText[0] == '/'))
    {
        char operator[2] = {tokenText[0], '\0'};

        nextToken();

        char *right = parseFactor();

        left = generateBinaryCode(left, operator, right);
    }

    return left;
}

char *parseExpression()
{
    char *left = parseTerm();

    while (currentToken == TOKEN_OPERATOR &&
           (tokenText[0] == '+' || tokenText[0] == '-'))
    {
        char operator[2] = {tokenText[0], '\0'};

        nextToken();

        char *right = parseTerm();

        left = generateBinaryCode(left, operator, right);
    }

    return left;
}

void parseDeclaration()
{
    char dataType[20];

    if (currentToken == TOKEN_INT)
        strcpy(dataType, "int");
    else if (currentToken == TOKEN_FLOAT)
        strcpy(dataType, "float");
    else if (currentToken == TOKEN_CHAR)
        strcpy(dataType, "char");
    else
        strcpy(dataType, "double");

    nextToken();

    if (currentToken == TOKEN_IDENTIFIER)
    {
        char variableName[256];

        strcpy(variableName, tokenText);

        semanticDeclare(variableName, dataType);

        nextToken();

        if (currentToken == TOKEN_OPERATOR &&
            tokenText[0] == '=')
        {
            nextToken();

            char *value = parseExpression();

            generateAssignmentCode(variableName, value);
        }

        if (currentToken == TOKEN_SEMICOLON)
            nextToken();
        else
            syntaxError();
    }
    else
    {
        syntaxError();
    }
}

void parseAssignment()
{
    char variableName[256];

    strcpy(variableName, tokenText);

    semanticIsDeclared(variableName);

    nextToken();

    if (currentToken == TOKEN_OPERATOR &&
        tokenText[0] == '=')
    {
        nextToken();

        char *value = parseExpression();

        generateAssignmentCode(variableName, value);

        if (currentToken == TOKEN_SEMICOLON)
            nextToken();
        else
            syntaxError();
    }
    else
    {
        syntaxError();
    }
}

void parseProgram()
{
    printf("\nStarting Syntax Analysis...\n");

    syntaxErrorFlag = 0;
    valueCount = 0;

    semanticReset();
    resetIntermediateCode();

    nextToken();

    if (currentToken != TOKEN_INT)
    {
        syntaxError();
        return;
    }

    nextToken();

    if (currentToken != TOKEN_IDENTIFIER)
    {
        syntaxError();
        return;
    }

    nextToken();

    if (currentToken != TOKEN_LPAREN)
    {
        syntaxError();
        return;
    }

    nextToken();

    if (currentToken != TOKEN_RPAREN)
    {
        syntaxError();
        return;
    }

    nextToken();

    if (currentToken != TOKEN_LBRACE)
    {
        syntaxError();
        return;
    }

    nextToken();

    while (currentToken != TOKEN_RBRACE && currentToken != 0)
    {
        if (currentToken == TOKEN_INT ||
            currentToken == TOKEN_FLOAT ||
            currentToken == TOKEN_CHAR ||
            currentToken == TOKEN_DOUBLE)
        {
            parseDeclaration();
        }

        else if (currentToken == TOKEN_IDENTIFIER)
        {
            parseAssignment();
        }

        else if (currentToken == TOKEN_RETURN)
        {
            nextToken();

            parseExpression();

            if (currentToken == TOKEN_SEMICOLON)
                nextToken();
            else
                syntaxError();
        }

        else
        {
            syntaxError();
            return;
        }

        if (syntaxErrorFlag || currentToken == TOKEN_UNKNOWN)
        {
            if (currentToken == TOKEN_UNKNOWN)
                syntaxError();

            return;
        }
    }

    if (currentToken == TOKEN_RBRACE)
    {
        nextToken();

        if (currentToken == 0)
        {
            if (syntaxErrorFlag == 0 && semanticErrorFlag == 0)
                printf("Syntax and Semantic Analysis Successful!\n");

            semanticPrintSymbolTable();
        }
        else
        {
            syntaxError();
        }
    }
    else
    {
        syntaxError();
    }
}