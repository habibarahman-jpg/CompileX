#ifndef SEMANTIC_H
#define SEMANTIC_H

extern int semanticErrorFlag;

void semanticReset();
int semanticDeclare(const char *name, const char *type);
int semanticIsDeclared(const char *name);
void semanticPrintSymbolTable();

#endif