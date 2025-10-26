/*This file is responsible for handling macros in the assembly source files.
It checks that the original .as file exists and is valid, looks for macro definitions (between mcro and mcroend), stores them in a table, and then creates a new .am file where every macro call is replaced with its content.
The main purpose of this file is to prepare the source code for the assembler so that there are no macros left, only plain assembly instructions.*/
#include "parser_macro.h"


int file_integrity_check(char *basename,Macro **macro_table)
{
	char *input_filename;
	FILE *test;
	char *output_filename;	
	Macro *table = NULL; /*Pointer to macro table (linked list)*/


	/*Build .as filename from base name*/
	input_filename= change_file_extension(basename, EXT_GIVEN);
	if (!input_filename) 
	{
		fprintf(stderr, "Error: Cannot allocate memory for .as filename\n");

		return 1;
	}

	/*Test if the input file exists*/
	test = fopen(input_filename, "r");
	if (!test) 
	{
		fprintf(stderr, "Error: Cannot open file %s\n", input_filename);
		free(input_filename);

		return 1;
	}
	fclose(test);

	/*Parse macros and build macro table*/
	if (check_macros(&table, input_filename) != 0) 
	{
		free(input_filename);

		return 1;
	}
	/*Create .am filename for macro-expanded output*/
	output_filename = change_file_extension(basename, EXT_MACRO);
	if (!output_filename) 
	{
		fprintf(stderr, "Error: Cannot allocate memory for .am filename\n");
		free(input_filename);

		return 1;
	}
	/*Write the expanded file with macro calls replaced*/
	if (expand_macros(table, input_filename, output_filename) != 0) 
	{
		free(input_filename);
		free(output_filename);

		return 1;
	}
	/*Clean up memory*/
	free(input_filename);
	free(output_filename);
	*macro_table = table;/*A function that sends a copy to free memory at the end of the program's execution.*/
	return 0;

}

int check_macros(Macro **table, char *filename)
{
	FILE *fp = fopen(filename, "r");
	char line[MAX_LINE_LENGTH] = {0};
	int in_macro = 0;/*Flag to track if we're inside a macro*/
	char word1[MAX_LINE_LENGTH] = {0}, word2[MAX_LINE_LENGTH] = {0}, word3[MAX_LINE_LENGTH] = {0};/*words of the line*/
	Macro *the_macro = NULL;
	int line_num = 0;/*Current line number, used for error reporting
*/
	int there_error = 0;

	if (!fp)
	{
		fprintf(stderr, "Error opening file %s\n", filename);
		there_error = 1;
		return 1;
	}

	/*Read each line of the file*/
	while (fgets(line, sizeof(line), fp))
	{
		int num_words;
		line_num++; /*Incrementing the line number counter*/

		if(strchr(line, '\n') == NULL && !feof(fp))
		{
			int clean;
			printf("Error: Line %d is too long.\n", line_num);
			there_error = 1;
			while ((clean = fgetc(fp)) != '\n' && clean != EOF);

		}

		num_words = sscanf(line, "%s %s %s", word1, word2, word3);



		if (num_words <= 0)	/* Skip empty lines */
			continue;

		if (strcmp(word1, "mcro") == 0)/* Start of a new macro definition */
		{
			Macro *addMacro = (Macro *)malloc(sizeof(Macro));
			if (num_words < 2)
			{
				fprintf(stderr, "Error: Missing macro name on line number %d\n",line_num);
				/*fclose(fp);*/
				there_error = 1;
				continue;
			}
			if (num_words > 2)
			{
				fprintf(stderr, "Error: Extra characters after macro name \"%s\" on line number %d\n", word2,line_num);
				/*fclose(fp);*/
				there_error = 1;
				continue;
			}

			
			if(addMacro == NULL)
			{
				fprintf(stderr,"error: Allocation failed on line number %d \n", line_num);
				there_error = 1;
				continue;
			}

			if(macro_builder(table,addMacro,word2))/* Initialize and add macro to table*/
			{
				printf("Error initializing and adding macro to table in line %d\n", line_num);
				there_error = 1;
				continue;
			}
			in_macro = 1;
			the_macro = addMacro;
		}
		/* End of current macro */
		else if (strcmp(word1, "mcroend") == 0)
		{
			if (num_words > 1)
			{
				fprintf(stderr, "Error: Extra characters after mcroend on line %d \n", line_num);
				/*fclose(fp);*/
				there_error = 1;
				continue;
			}
			in_macro = 0;
			the_macro = NULL;
		}

		else if (in_macro) /*Add line to current macro*/
		{
			if(add_line(the_macro,line))
			{
				/*fclose(fp);*/
				printf("Error: Failed to insert into macro table. In line %d \n",line_num);
				there_error = 1;
				continue;
			}
		}
	}

	fclose(fp);
	return there_error;
}


int expand_macros(Macro *table, char *input_filename, char *output_filename)
{
	FILE *input_file = fopen(input_filename, "r");
	FILE *output_file;
	char line[MAX_LINE_LENGTH] = {0};
	char word[50] = {0};
	int i;
	int macro_index;/*Holds the index/type_name of the macro if found*/
	int in_macro = 0;/*Flag to track whether we are inside a macro definition*/
	int line_num = 0;/*Current line number, used for error reporting
*/
	int error = 0;

	if (!input_file)
	{
		fprintf(stderr, "Error: Cannot open input file %s\n", input_filename);
		return 1;
	}

	output_file = fopen(output_filename, "w");
	if (!output_file)
	{
		fprintf(stderr, "Error: Cannot create output file %s\n", output_filename);
		fclose(input_file);
		return 1;
	}

	/*Read line-by-line from input file*/
	while (fgets(line, sizeof(line), input_file))
	{
		line_num++; /*Incrementing the line number counter*/

		if(strchr(line, '\n') == NULL && !feof(input_file))
		{
			int clean;
			printf("Error: Line %d is too long.\n", line_num);
			error = 1;
			while ((clean = fgetc(input_file)) != '\n' && clean != EOF);

		}
		if(strcmp(line,"\n") == 0)/*Skip empty lines*/
		{
			fputs(line, output_file);
			continue;
		}
		if(empty_line(line) == 0)/*The line contains only whitespace characters.*/
		{
			fputs(line, output_file);
			continue;
		}

		line[strcspn(line,"\n")] = '\0';/*Remove newline character*/

		sscanf(line, "%s", word);/*Extract first word of the line*/
		
		/*Ignore macro/macroend blocks*/
		if (strcmp(word, "mcro") == 0) 
		{
			in_macro = 1;
			continue;
		}

		if( strcmp(word, "mcroend") == 0)
		{

			in_macro=0;
			continue;
		}

		if(in_macro)
		{
			continue;
		}

		/*Check if first word is a macro call*/
		macro_index = find_macro(table, word);
		if (macro_index != -1)
		{
			Macro *head = table;/*Used to traverse the macro linked list*/
			/*Found macro — insert its content into output*/
			while(head != NULL)
			{
				if(macro_index == head->type_name)
				{
					for(i = 0; i < head->line_count; i++)
					{
						fputs(head->lines[i], output_file);
						fputs("\n",output_file);
					}
					break;
				}
				head = head->next_macro;
			
			}
			macro_index = -1;
		}
		else/*Not a macro — write the line as-is*/
		{
		
			fputs(line, output_file);
			fputs("\n",output_file);
		}
		
	}

	fclose(input_file);
	fclose(output_file);

	

	return error; /* הצלחה */
}


/*A function that receives the name of a macro, if it exists, returns the index where it is found, otherwise it returns -1 (which means not found).*/
int find_macro(Macro *table, char *name) 
{
	Macro *head = table;
	while( head != NULL) 
	{
		if (strcmp(head->name, name) == 0)
			return head->type_name;
		head = head->next_macro;
	}
	return -1;
}

/*			---			---			---	*/

/*Add a new macro to a table*/
int add_macro(Macro **table, Macro *node) 
{

	/*Check for reserved word*/
	if (is_opcode(node->name) || is_directive(node->name) || is_reserved(node->name) || is_register(node->name)) 
	{
		fprintf(stderr, "Error, macro name \"%s\" is a reserved word\n", node->name);
		return 1;
	}

	/*Check for duplicate macro name*/
	if (find_macro(*table, node->name) != -1) {
		fprintf(stderr, "Error, macro already defined\n");
		return 1;
	}

	/*Insert into table (at end of list)*/
	if(*table == NULL)
	{
		*table = node;
	}
	else
	{
		Macro *head = *table;
		while(head->next_macro != NULL)
		{
			head = head->next_macro;
		}
		head->next_macro = node;
	}

	return 0;
}

/*		---		---		---		---		*/

int macro_builder (Macro **table, Macro *macro,char *name)
{
	int i = 1;
	Macro *head = *table;
	strcpy(macro->name, name);/*Copy macro name*/
	macro->line_count = 0;/*Initialize line counter*/
	macro->next_macro = NULL;
	macro->lines = NULL;/*Initialize empty line array*/

	/*Generate unique type_name (index) for the macr*/
	while(head != NULL)
	{
		i++;
		head = head->next_macro;
	}
	macro->type_name = i;
	if(add_macro(table, macro))/*Add the macro to the table*/
	{
		return 1;
	}
	return 0;
	
}

int add_line(Macro *macro, char *line)
{
	char **temp;
	temp = realloc(macro->lines, ((macro->line_count)+1)*sizeof(char*));/*Reallocate lines array to hold one more line*/
	line[strcspn(line, "\n")] = '\0';/*Remove newline*/
	if(temp == NULL)
	{
		fprintf(stderr,"error: failed tp realloc lines array\n");
		return 1;
	}
	macro->lines = temp;

	macro->lines[macro->line_count] = malloc(MAX_LINE_LENGTH * sizeof(char));/*Allocate space for the new line*/
	if(macro->lines[macro->line_count] == NULL)
	{
		fprintf(stderr, "error: failed to malloc line buffer\n");
		return 1;
	}
	
	/*Copy the content and ensure null-termination*/
	strcpy(macro->lines[macro->line_count], line);
	macro->lines[macro->line_count][MAX_LINE_LENGTH-1] = '\0';

	macro->line_count ++;

	return 0;
}

int empty_line(char *line)
{
	int i = 0;
	while(line[i]  != '\0')
	{
		if(!isspace(line[i]))
			return 1;
		i++;
	}
	return 0;
}
