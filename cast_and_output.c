/*
 * This file is all about turning our assembler results
 * (instructions, data, labels) into output files.
 *
 * The idea is simple:
 * - We print everything in base-4, but with letters a/b/c/d instead of digits.
 * - First we write the .ob file (the real machine code).
 * - Then we check if there are ENTRY or EXTERN labels,
 *   and only if yes, we also create .ent and/or .ext files.
 *
 * Why base-4 with letters? It's just the format that the exercise
 * asked for. So for example: 0 = 'a', 1 = 'b', 2 = 'c', 3 = 'd'.
 *
 * Most of the work here is just converting numbers into
 * strings in that format and printing them to files.
 */


#include "cast_and_output.h"

/*Creates the .ob file (object file).*/
void write_file_ob(char *basename, coding *code_table, int ic, symboles_data *data_table, int dc) 
{
	char *filename; /*dynamically allocated name for output file */
	FILE *fp;/*pointer to the output .ob file */
	int i; /*loop counter */

	char ic_base4_str[MAX_ADDRESS_CHAR], dc_base4_str[MAX_ADDRESS_CHAR];
	char address_str[MAX_ADDRESS_CHAR], word_str[MAX_WORD_CHAR];

 
	filename = change_file_extension((char *)basename, EXT_BINARY);
	if(!filename) 
	{
		fprintf(stderr, "Error: Memory allocation failed for filename\n");
		return;
	}

	fp = fopen(filename, "w");
	if(!fp) 
	{
		fprintf(stderr, "Error: Cannot open file %s for writing\n", filename);
 		free(filename);
		return;
	}
/*Printing instruction code*/
    
	ic_dc_to_base4(ic, ic_base4_str);
	ic_dc_to_base4(dc, dc_base4_str);
	fprintf(fp, "%s\t%s\n", ic_base4_str, dc_base4_str);

	/* Print all instructions */
	for(i = 0; i < ic; i++)
	{
		int_to_base4(code_table[i].address, MAX_ADDRESS_CHAR-1 , address_str);
		short_to_base4(code_table[i].word, MAX_WORD_CHAR-1 , word_str);
		fprintf(fp, "%s\t%s\n", address_str, word_str);
	}

    /* Printing all data */
	for(i = 0; i < dc; i++) 
	{
		int_to_base4(data_table[i].dc_address_data, MAX_ADDRESS_CHAR-1, address_str);
		int_to_base4(data_table[i].value_data, MAX_WORD_CHAR-1 , word_str);
		fprintf(fp, "%s\t%s\n", address_str, word_str);
	}

	fclose(fp);
	free(filename);
}

/*A function that checks whether there are EXTERN or ENTRY labels in the symbol table and the auxiliary table that we defined in order to know whether to create the file or not. 
has_extern\entry This is a flag that, once we find a symbol, becomes 1, thus indicating whether the symbol type exists in the tables.*/
void check_and_write_files(char *basename, symboles *table_symbles, int count_symboles, fixing_address_label *fixing_help_table, int fix_count) 
{
	int has_entry = 0; /*flag: at least one entry exists */
	int has_extern = 0; /*flag: at least one extern exists */
	int i, j;
	char *label;




   
	for (i = 0; i < count_symboles; i++)
	{


		if (table_symbles[i].ent_ext == ENTRY) /*ent_ext==1 → ENTRY symbol */
		{
			has_entry = 1;

		}
		if (table_symbles[i].ent_ext == EXTERN) 
		{
           /*Checks if a label of type extern has instances in the revision table*/
			label = table_symbles[i].name_symbole;
			for (j = 0; j < fix_count; j++) 
			{
				if (strcmp(fixing_help_table[j].label_name, label) == 0) 
				{

					has_extern = 1;


					break;
				}
			}
		}
	}


	if (has_entry != 0 ) 
	{

		write_file_ent(basename, table_symbles, count_symboles);
	}
	if (has_extern != 0) 
	{

		write_file_ext(basename, table_symbles, count_symboles, fixing_help_table, fix_count);
	}

}



void write_file_ent(char *basename, symboles *table_symbles, int count_symboles) 
{
	char *filename;
	FILE *fp;
	char address_str[MAX_ADDRESS_CHAR]; /* 4 characters + end of string*/
	int i;


	filename = change_file_extension(basename, EXT_ENTRY);

	if (!filename) 
	{
		fprintf(stderr, "Memory allocation error in write_ent_file\n");
		return;
	}

	fp = fopen(filename, "w");
	if (!fp) 
	{
		fprintf(stderr, "Error: Cannot open file %s for writing\n", filename);
		free(filename);
		return;
	}




	for (i = 0; i < count_symboles; i++) 
	{
 		if (table_symbles[i].ent_ext == ENTRY) /*ent_ext==1 → ENTRY */
		{
			int_to_base4(table_symbles[i].address_symbole , MAX_ADDRESS_CHAR-1 , address_str);

			fprintf(fp, "%s\t%s\n", table_symbles[i].name_symbole, address_str);


		}
	}

	fclose(fp);
	free(filename);
}


void write_file_ext(char *basename, symboles *table_symbles, int count_symboles, fixing_address_label *fixing_help_table, int fix_count)
{
	char *filename;
	FILE *ext_file;
	int i, j;
	char address_base4[MAX_ADDRESS_CHAR]; /* 4 characters + end of string */
	char *label;

	filename = change_file_extension((char *)basename, ".ext");
	if (filename == NULL) 
	{
		fprintf(stderr, "Memory allocation failed in write_ext_file\n");
		return;
	}

	ext_file = fopen(filename, "w");
	if (ext_file == NULL) 
	{
		fprintf(stderr, "Cannot open %s for writing\n", filename);
		free(filename);
		return;
	}

	for (i = 0; i < count_symboles; i++) 
	{
		if (table_symbles[i].ent_ext == EXTERN) /*ent_ext==2 → EXTERN */
		{
			label = table_symbles[i].name_symbole;

			for (j = 0; j < fix_count; j++) 
			{
				if (strcmp(fixing_help_table[j].label_name, label) == 0) 
				{
/*+100 because IC starts at 100 */
					int_to_base4(fixing_help_table[j].code_index + MEMORY_START_ADDRESS, MAX_ADDRESS_CHAR-1 , address_base4);


						fprintf(ext_file, "%s\t%s\n", label, address_base4);

				}
			}
		}
	}

	fclose(ext_file);
	free(filename);
}



void ic_dc_to_base4(int val, char *out) 
{
	char temp[MAX_ADDRESS_CHAR]; /*temporary buffer for reversed digits */
	int i = 0;
	int j;

	if(val == 0) 
	{
		out[0] = BASE4_DIGIT_0;
		out[1] = '\0';
		return;
	}

	while(val > 0) 
	{
		int remainder = val % BASE_FOUR;
		switch (remainder) 
		{
			case 0: temp[i++] = BASE4_DIGIT_0; 
				break;
			case 1: temp[i++] = BASE4_DIGIT_1; 
				break;
			case 2: temp[i++] = BASE4_DIGIT_2; 
				break;
			case 3: temp[i++] = BASE4_DIGIT_3; 
				break;
		}
		val /= BASE_FOUR;
	}
    /*Reverse the order.*/
	for(j = 0; j < i; j++) 
	{
		out[j] = temp[i - j - 1];
	}
	out[i] = '\0';
}

void int_to_base4(int val, int num_digits, char *out)
{
	int i;
	unsigned int unsign_val;

	/* if the number is negative, we add 1024
       because we only have 10 bits space.
       For example -1 becomes 1023. */
	if(val < 0) 
	{
		unsign_val = val + NUM_ACCESS_FOR_TEN_BITS;  
/*When it comes to a negative number, we actually add 1024 to it as the number of bits that can be when a number is represented in 10 bits.*/
	} 
	else 
	{
		unsign_val = val;
	}

	for(i = num_digits - 1; i >= 0; i--) 
	{
		switch (unsign_val % BASE_FOUR) 
		{
			case 0: out[i] = BASE4_DIGIT_0; 
				break;
			case 1: out[i] = BASE4_DIGIT_1; 
				break;
			case 2: out[i] = BASE4_DIGIT_2; 
				break;
			case 3: out[i] = BASE4_DIGIT_3; 
				break;
		}
		unsign_val /= 4;
	}

	out[num_digits] = '\0'; 
}/*A function that divides directly by 4 and does not treat the number as binary.*/



void short_to_base4(unsigned short val, int num_digits, char *out) 
{
	int i;
	unsigned short two_bits;

	for(i = num_digits - 1; i >= 0; i--) 
	{
        
		two_bits = val & MASK;   /* take only the last 2 bits (like %4) */
		switch (two_bits) 
		{
			case 0: out[i] = BASE4_DIGIT_0; 
				break;
			case 1: out[i] = BASE4_DIGIT_1; 
				break;
			case 2: out[i] = BASE4_DIGIT_2; 
				break;
			case 3: out[i] = BASE4_DIGIT_3; 
				break;
		}
		val >>= SHIFT_RIGHT; /* move to the next 2 bits to the right */

	}
	out[num_digits] = '\0';
}

