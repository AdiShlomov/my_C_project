#ifndef DATA_H
#define DATA_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "file_utils.h"
#include "structs.h"
#include "pass_one.h"
#include "file_utils.h"
#include "label.h"

/* constants for matrix parsing state */
#define IN_ROW -1/* currently inside [row] */
#define END_ROW 1/* finished reading row */
#define IN_COL -2/* currently inside [col] */
#define DONE 0  /* no longer inside matrix brackets */

#define MAX_10BIT_SIGNED 511/*largest positive value representable in 10-bit signed*/
#define MIN_10BIT_SIGNED -512/*smallest negative value representable in 10-bit signed*/

extern int current_line_num;/* keeps the current line number for error messages */

/*The function receives a data row, a data table, and the current DC address. And fills the table with all the required data.*/
int handle_directive(char *command, char *line, symboles_data **table_data, int *dc, 
			entry_extern **entry_table, int *count_entry,
			entry_extern **extern_table, int *count_extern,
			symboles **table_symboles, int *count_symboles,
			int line_num);

/*Fills a row in a table by dynamic allocation*/
int fill(symboles_data **table_data, int *dc, int value);

/* * Adds a new entry label (with its line number) to the entry table. Returns 0 on success, 1 on memory allocation failure.*/
int fill_entry(entry_extern **table, int *count, char *name, int line_num);

/*Adds a new extern label (with its line number) to the extern table. Returns 0 on success, 1 on memory allocation failure.*/
int fill_extern(entry_extern **table, int *count, char *name, int line_num);

#endif
