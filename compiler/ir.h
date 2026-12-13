#ifndef IR_H
#define IR_H

#define MAX_IR 100

extern char intermediateCode[MAX_IR][256];
extern int irCount;

char *generateBinaryCode(char *left, char *operator, char *right);
void generateAssignmentCode(char *target, char *value);
void resetIntermediateCode();

#endif