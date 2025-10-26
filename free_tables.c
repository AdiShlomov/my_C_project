/*
 * Purpose: This file is responsible for cleaning up all memory allocated 
 * during the assembler's execution. It frees macros, symbol tables, data tables,
 * code arrays, and helper tables to prevent memory leaks.
 */

#include "free_tables.h"

/* Frees the entire list of macros */
int free_all(Macro *table)
{
	free_macro_table(table);
	return 0;
}

/* Frees a linked list of macros and all their lines */
void free_macro_table(Macro *table)
{
	while(table != NULL)
	{
		int i = 0;
		Macro *macro = table; /*store current macro*/
		table = table->next_macro;/*move to next macro*/
		
		/*Free each line in the macro*/
		for(;i < macro->line_count ;i++)
		{
			free(macro->lines[i]);
		}
		free(macro->lines);/*Free lines array*/
		free(macro);/*Free macro struct itself*/
	}

}

/* Frees all other dynamically allocated structures */
void free_resources(char *filename, symboles *table_symboles, symboles_data *table_data, coding *code_word,
                    entry_extern *entry_table, int count_entry, entry_extern *extern_table, int count_extern,
                    fixing_address_label *fixing_help_table) 
{
	int i;
	if (filename) free(filename);
	if (table_symboles) free(table_symboles);
	if (table_data) free(table_data);
	if (code_word) free(code_word);
	if (entry_table) 
	{
		for (i = 0; i < count_entry; i++)
			free(entry_table[i].name);/*free each name in entry table*/
		free(entry_table);
	}
	if (extern_table) 
	{
		for (i = 0; i < count_extern; i++)
			free(extern_table[i].name);/*free each name in extern table*/
		free(extern_table);
	}
	if (fixing_help_table) free(fixing_help_table);
}

