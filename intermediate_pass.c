/* Purpose: Updates symbol addresses and marks labels as ENTRY or EXTERN. Prints errors if labels are missing or conflicting. */

#include "intermediate_pass.h"

/*Updating the addresses in the symbol table and inserting the label type, either EXTERN or ENTRY, into the table*/
void process_pending_symbols(symboles *symbol_table, int count_symboles, entry_extern **entry_table, int count_entry, entry_extern **extern_table, int count_extern, int ic)
{
	int i;
	int j;
	int found;/*A flag that checks whether this is a label that has already been defined.*/

/*Updating the addresses in the symbol table*/
	for (i = 0; i < count_symboles; i++) 
	{
		/*The address of DATA type symbols – receives the addition of IC.*/
		if (symbol_table[i].type_ic_or_dc == 1) 
		{
			symbol_table[i].address_symbole += MEMORY_START_ADDRESS + ic;
		}
		/*Otherwise, it is a symbol of instruction, so we will only add 100.*/
		else
		{
			symbol_table[i].address_symbole += MEMORY_START_ADDRESS;

		}
	}


	/*ENTRY marking*/ 
	for (i = 0; i < count_entry; i++) 
	{
		found  = 0;/*Reset flag for each entry label*/
		for (j = 0; j < count_symboles; j++) 
		{
			if (strcmp((*entry_table)[i].name, symbol_table[j].name_symbole) == 0) 
			{
				symbol_table[j].ent_ext = ENTRY; /*Mark symbol as ENTRY*/
				found = 1;/*Label found*/
				break;/*Stop searching once found*/
			}
		}
		if (!found) 
		{
			printf("ERROR in line %d: Entry label \"%s\" not defined\n", (*entry_table)[i].line_num, (*entry_table)[i].name);
			return;/*Stop processing on error*/
		}
	}

	/*EXTERN marking*/  
	for (i = 0; i < count_extern; i++) 
	{
		found =0;/*Reset flag for each extern label*/
		for (j = 0; j < count_symboles; j++) 
		{
			if (strcmp((*extern_table)[i].name, symbol_table[j].name_symbole) == 0) 
			{
				found = 1;/*Label found*/
				if (symbol_table[j].ent_ext == ENTRY) 
				{
					printf("ERROR: Label \"%s\" cannot be both EXTERN and ENTRY\n", (*extern_table)[i].name);
					return;
				}
				symbol_table[j].ent_ext = EXTERN;/*Mark symbol as EXTERN*/  
				break;
			}
		}
		if (!found) 
		{
			printf("ERROR in line %d: Extern label \"%s\" not defined in file\n", (*extern_table)[i].line_num, (*extern_table)[i].name);
			return;/*Stop processing on error*/
		}
	}


}


