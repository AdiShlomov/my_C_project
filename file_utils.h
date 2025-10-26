#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "parser_macro.h"
#include "help_tables.h"

#define EXT_GIVEN ".as" /*Extension for the given file*/
#define EXT_MACRO ".am"   /* Extension for macro layout */
#define EXT_BINARY ".ob"  /* Binary file extension */
#define EXT_EXTERNAL ".ext" /* Extension for external labels */
#define EXT_ENTRY ".ent"    /* Extension for internal labels */


/*Changes the extension of a given file name and returns the new name. Allocates new memory for the updated file name (caller must free).*/
char *change_file_extension(char *filename, char *extension);

/*Receives a line and returns one if: there is a comma at the beginning or end of the line and if there are two consecutive commas without a parameter between them*/
int check_line_punctuation(char *line);

/*Checks if commas between operands are placed correctly.
  Returns 1 if a comma is missing, extra, or misplaced (e.g., double commas, leading/trailing commas),
  and 0 if the syntax is valid.*/
int check_comma(char *args);


#endif
