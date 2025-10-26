/* This file is responsible for the second stage of the assembler. It goes through all the labels that have not yet been set, updates their addresses with code words, and marks their type (external or movable). At the end of the file, it writes the object file and the entry and extern companion files. */

#include "pass_two.h"

int file_pass_two(char *basename, symboles *table_symbles, int count_symboles, symboles_data *table_data, int dc, coding *code_word, int ic, fixing_address_label *fixing_help_table, int fix_count)
{
	int i;
	int j;
	int original_address; /*holds resolved label address
*/
	int aer_type; /*external or relocatable*/
	char *label_name; /*current label to resolve*/
	int index_position;/*position in code_word to fix*/
	int found_label = 0;/*flag: whether label was found in symbol table*/

	/*Loop through all labels that need to be fixed*/
	for (i = 0; i < fix_count; i++) 
	{

		label_name = fixing_help_table[i].label_name;
		index_position = fixing_help_table[i].code_index;
		found_label = 0;
		/*Search for label in symbol table*/
		for (j = 0; j < count_symboles; j++) 
		{
			if (strcmp(label_name, table_symbles[j].name_symbole) == 0)
			{
				found_label = 1;

				if (table_symbles[j].ent_ext == EXTERN)
				{
					original_address = 0;
					aer_type = ARE_EXTERNAL;
				}	
				else
				{
					original_address = table_symbles[j].address_symbole;
					aer_type = ARE_RELOCATABLE;
				}




				/*Step 1: Clear old address and ARE bits*/
				code_word[index_position].word &= ~(ADDRESS_MASK | ARE_MASK);

				/*Step 2: Set new address and ARE type*/
				code_word[index_position].word |= (original_address << AER_SHIFT) | aer_type;




				break; /*move to next label*/
			}

		}
		if (!found_label) 
		{
			printf("Error: Label \"%s\" used but not defined on line %d\n", label_name, fixing_help_table[i].line_num);
			return 1;
		}
		
	}

	/*Write the object file with updated code and data*/
	write_file_ob(basename, code_word, ic, table_data, dc);

	/*Write entries and externals files*/
	check_and_write_files(basename, table_symbles, count_symboles, fixing_help_table, fix_count);
	
	return 0;

}


