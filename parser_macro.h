#ifndef PARSER_MACRO_H
#define PARSER_MACRO_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "help_tables.h"
#include "file_utils.h"

#define MAX_LINE_LENGTH	 82 /* maximum number of characters per line in a source file*/


/* Macro structure */
typedef struct Macro
{
	char name[MAX_LINE_LENGTH];/*Save the macro name*/
	char **lines;/*The macro's array of rows, each row is a string - will point to the address where the array with the code begins*/
	int line_count;/*Save macro line number*/
	int type_name; /* Designed to give a numerical name (code) to each type of macro (instead of its location in the table)*/
	struct Macro *next_macro;/*Pointer to next macro*/
} Macro;


/*The main file handling function*/
int file_integrity_check(char *basename,Macro **macro_table);

/*Parses macros from the input file and builds the macro table.*/
int check_macros(Macro **table, char *filename);

/*Adds a new macro to the macro table if it’s not a reserved word.*/
int add_macro(Macro **table, Macro *node);

/*Finds a macro by name in the macro table. Returns its type index if found, -1 otherwise.*/
int find_macro(Macro *table, char *name);

/*Expands macros from the macro table into the output file.*/
int expand_macros(Macro *table, char *input_filename, char *output_filename);

/*Initializes and builds a macro object and adds it to the table.*/
int macro_builder (Macro **table, Macro *macro,char *name);

/*Adds a new line to an existing macro definition.*/
int add_line(Macro *macro, char *line);

/*Returns 0 if the line only contains whitespace characters, if it contains any other character, 1 is returned.*/
int empty_line(char *line);

#endif
