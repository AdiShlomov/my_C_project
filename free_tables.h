#ifndef FREE_TABLES_H
#define FREE_TABLES_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "parser_macro.h" 
#include "help_tables.h"
#include "structs.h"

/*When the function is run, all tables will be released.*/
int free_all(Macro *table);

/*Frees all dynamically allocated memory used by the macro table.*/
void free_macro_table(Macro *table);

/* Frees all memory allocated by the program in case of an error */
void free_resources(char *filename, symboles *table_symboles, symboles_data *table_data, coding *code_word,
                    entry_extern *entry_table, int count_entry, entry_extern *extern_table, int count_extern,
                    fixing_address_label *fixing_help_table);

#endif
