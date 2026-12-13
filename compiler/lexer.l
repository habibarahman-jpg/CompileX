%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tokens.h"

char tokenText[256];
int lexerLine = 1;

int showTokens = 1;

void printToken(const char *type, const char *value)
{
    if (showTokens)
    {
        printf("LINE %d | %-12s | %s\n", lexerLine, type, value);
    }
}
%}

%option noyywrap
%option never-interactive

%%

"int" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_INT;
}

"float" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_FLOAT;
}

"char" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_CHAR;
}

"double" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_DOUBLE;
}

"void" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_VOID;
}

"return" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_RETURN;
}

"if" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_IF;
}

"else" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_ELSE;
}

"while" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_WHILE;
}

"for" {
    strcpy(tokenText, yytext);
    printToken("KEYWORD", yytext);
    return TOKEN_FOR;
}

[a-zA-Z_][a-zA-Z0-9_]* {
    strcpy(tokenText, yytext);
    printToken("IDENTIFIER", yytext);
    return TOKEN_IDENTIFIER;
}

[0-9]+(\.[0-9]+)? {
    strcpy(tokenText, yytext);
    printToken("NUMBER", yytext);
    return TOKEN_NUMBER;
}

"=="|"!="|"<="|">="|"++"|"--"|"&&"|"||" {
    strcpy(tokenText, yytext);
    printToken("OPERATOR", yytext);
    return TOKEN_OPERATOR;
}

[+\-*/%=<>] {
    strcpy(tokenText, yytext);
    printToken("OPERATOR", yytext);
    return TOKEN_OPERATOR;
}

"(" {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_LPAREN;
}

")" {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_RPAREN;
}

"{" {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_LBRACE;
}

"}" {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_RBRACE;
}

";" {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_SEMICOLON;
}

"," {
    strcpy(tokenText, yytext);
    printToken("SYMBOL", yytext);
    return TOKEN_COMMA;
}

\n {
    lexerLine++;
}

[ \t\r]+ ;

. {
    strcpy(tokenText, yytext);
    printToken("UNKNOWN", yytext);
    return TOKEN_UNKNOWN;
}

%%