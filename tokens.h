#ifndef TOKEN_H
#define TOKEN_H

#include <stdio.h>
//Skip single-line comments,Multiple-line comments and pre processive directive.
void skip_and_tokenize(FILE* input_file);
// Main tokenizer
void tokenizer(char ch,FILE *fp);

// Utility
int countcharacter(char *ptr, char ch);

// Token checks
void check_keyword(char ch,FILE *fp);
void check_constant(char *words, FILE* fp);
void check_operator(char ch,FILE* fp);
void check_symbol(char ch,FILE* fp);

#endif