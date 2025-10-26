#ifndef LABEL_H
#define LABEL_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "structs.h"
#include "help_tables.h"
#include "parser_macro.h"

#define MAX_LINE_LENGTH 82 /*maximum allowed line length in the source file (82 chars)*/
#define CODE 0 /*flag indicating a code label*/
#define DATA 1 /*flag indicating a data label*/


/*Adds a label to the symbol table if not already present. Allocates memory dynamically and updates label count.*/
int insert_symbol(char *word1,symboles **table_symboles,int *ic,int type,int *count_symboles,Macro *macro);
/*Receives a label name and other parameters and checks whether it is written correctly.*/
int is_valid_label_macro(char *word1,Macro *macro);

/*is_valid_label: checks general label validity (not reserved, starts with letter, letters/digits only) */
int is_valid_label(char *word1);

#endif
