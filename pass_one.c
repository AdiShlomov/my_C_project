/*This file implements the **first pass of the assembler**. It reads the input file line by line, checks syntax and punctuation, handles labels, directives, and instructions, builds symbol and data tables, manages unresolved label references, and prepares the code and data for the second pass. It also reports errors found in the source file and ensures memory is correctly allocated and freed.
*/

#include "pass_one.h"


int current_line_num = 0;

/*Performs the first pass on the input file (.am)*/
int file_pass_one(char *basename, Macro *macro)
{

	char *filename = NULL;/*Full .am filename*/
	FILE *fp = NULL;/*File pointer for reading*/
	symboles *table_symboles = NULL;/*Setting the symbol table*/
	int count_symboles = 0;/*Number of symbols in the table*/
	symboles_data *table_data = NULL;/*Data table*/
	int ic = 0;/*Instruction counter*/
	int dc = 0;/*Data counter*/
	coding *code_word = NULL;/*The memory table is dynamically allocated.*/
	int code_word_size = 0;/*Size of the code_word array*/
	fixing_address_label *fixing_help_table = NULL;/*Helper table for unresolved labels*/
	int fix_count = 0;/*Number of entries in fixing_help_table*/
	entry_extern *entry_table = NULL;/*Table of entry symbols*/
	entry_extern *extern_table = NULL;/*Table of extern symbols*/
	int count_entry = 0;/*Number of entry symbols*/
	int count_extern = 0;/*Number of extern symbols*/
	int i = 0;
	int error = 0;/*Error flag*/
	int line_num = 0;/*Line number in the source file*/
	int status;/*Return status from second pass*/
	char line[MAX_LINE_LENGTH] = {0};/*Current line buffer*/

	/*Change file extension to .am*/
	filename = change_file_extension(basename, EXT_MACRO);
	if (!filename) 
	{
		fprintf(stderr, "Error: Cannot allocate memory for .am filename\n");
		return 1;
	}

	fp = fopen(filename, "r");
	if (!fp) 
	{
		fprintf(stderr, "Error: Cannot open file %s\n", filename);
		free(filename);
		return 1;
	}
/* Check the integrity of each line in the file*/
	table_data = malloc(sizeof(symboles_data));

	if (!table_data)
	{
		fprintf(stderr, "Memory allocation failed for table_data\n");
		fclose(fp);
		free(filename);
		return 1;
	}

	/*Read the file line by line*/
	while (fgets(line, sizeof(line), fp))
	{
		char *token= NULL;/*Token from strtok*/
		char *label = NULL;/*Label in line, if any*/
		char *command = NULL;/*Opcode or directive*/
		char *operand_str = NULL;/*Operand string*/
		char *after;/*A pointer that checks whether there is an invalid comma after the word.*/
		char *bad_prefix;/*A pointer to a string (char *) containing the name of the opcode or directive found.*/
		char word1[MAX_LINE_LENGTH] = {0};/*First word buffer*/
		int len;
		int symbol_type = -1;/*CODE or DATA*/
		int result = 0;/*Result of directive/instruction handling*/
		int comma_flag;/*Used to indicate if there is an extra comma after the command name.*/
		line_num++;


		len = strlen(line);
		if (len > MAX_LINE_LENGTH || (len > 0 && line[len - 1] != '\n')) 
		{
			printf("Error on line %d: line exceeds 80 characters\n",line_num);
			error = 1;
			continue;
		}
		line[strcspn(line, "\n")] = '\0';
		if(check_line_punctuation(line) != 0)
		{
			printf("error in line %d\n", line_num);
			error = 1;
			continue;
		}

		token = strtok(line, " \t");
		if (!token)
		{
			continue; /*empty line*/
		}
		strcpy(word1, token);
		len = strlen(word1);
		
		if(word1[0] == ';')/*check comments*/
		{
			continue;
		}
		after = line + strlen(word1);


		while(*after == ' ' || *after == '\t')/* Skipping spaces*/
		{
			after++;
		}

		if(*after == ',')/*Check for extra commas*/
		{
			fprintf(stderr, "Error: Extra comma after '%s' on line %d \n", word1, line_num);
			error = 1;
			continue;
		}

		/*Handle label*/
		if(len > 0 && word1[len - 1] == ':') 
		{
			word1[len - 1] = '\0'; 
			label = word1;
			token = strtok(NULL, " \t");
			if (!token) 
			{
				fprintf(stderr, "Error: Label without command or data. on line %d\n", line_num);
				error = 1;
				continue;
			}
			command = token;
		}
		else /*The other case is when there is no label, the first word is a command or data*/
		{ 
			command = word1;
	
		}

		if (!command) 
		{
			fprintf(stderr, "Missing command on line %d\n", line_num);
			error = 1;
			continue;
		}
				
		operand_str = strtok(NULL, "");

		/*Determine symbol type*/
		if (is_opcode(command)) 
		{
			symbol_type = CODE;
		}
		else if (is_directive(command)) 
		{
			symbol_type = DATA;
		}
		else 
		{

			bad_prefix = detect_missing_space(command, &comma_flag);

			if (comma_flag) 
			{
				fprintf(stderr, "Error: There is a comma after the command name: '%s' on line %d\n", command, line_num);
				error = 1;
				continue;  
			}

			else if (bad_prefix) 
			{
				fprintf(stderr, "Error: Missing space after '%s' on line %d (got '%s')\n", bad_prefix, line_num, command);
				error = 1;
				continue;  
			}


			fprintf(stderr, "Error: Unrecognized word: %s on line %d\n", command, line_num);
			error = 1;
			continue;	
		}

		/* Insert label into symbol table if present*/
		if (label) 
		{
			int address = (symbol_type == CODE) ? ic : dc;
			if (insert_symbol(label, &table_symboles, &address, symbol_type, &count_symboles, macro))
			{
				fprintf(stderr, "Error: Label \"%s\" already exists or is invalid. on line %d\n", label, line_num);
				error = 1;
			}
		}
 
		
		current_line_num = line_num;

		if (symbol_type == DATA) /*handle directive*/
		{		
			result = handle_directive(command, operand_str, &table_data, &dc,
                                      &entry_table, &count_entry,
                                      &extern_table, &count_extern,
                                      &table_symboles, &count_symboles,
                                      line_num);
				

		} 
		else /*handle instruction*/
		{
					
			result = handle_instruction(command, operand_str, &code_word, &ic, &fixing_help_table, &fix_count, &code_word_size);

		}
		if (result != 0) 
		{
			printf("Error in line %d\n", line_num);
			error = 1;
			continue;
		}



	}


	if(ic + dc > 156) 
	{
		fprintf(stderr, "Error: Total memory (IC + DC) exceeds 156 words.\n");
		fclose(fp);
		free_resources(filename, table_symboles, table_data, code_word, entry_table, count_entry, extern_table, count_extern, fixing_help_table);

		return 1; 
	}
        
	fclose(fp);

	if(error != 0) 
	{
		free_resources(filename, table_symboles, table_data, code_word, entry_table, count_entry, extern_table, count_extern, fixing_help_table);

		return 1;
	}

	/*Process symbols after first pass*/
	process_pending_symbols(table_symboles, count_symboles,
                            &entry_table, count_entry,
                            &extern_table, count_extern, ic);


	for(i = 0; i < ic; i++) 
	{
		code_word[i].address += 100;
	}

	for(i = 0; i < dc; i++) 
	{
		table_data[i].dc_address_data += 100 + ic;
	}



	status = file_pass_two(basename, table_symboles, count_symboles, table_data, dc, code_word, ic, fixing_help_table, fix_count);	

		
	free_resources(filename, table_symboles, table_data, code_word, entry_table, count_entry, extern_table, count_extern, fixing_help_table);


	return (status != 0) ? 1 : 0;

}
