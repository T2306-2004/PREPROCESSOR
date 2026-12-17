#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>

void remove_comments(FILE *fp, FILE *out);
void file_inclusion(FILE *fp, FILE *out);
void macro_substitution(FILE *fp, FILE *out);

#endif