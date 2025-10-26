/* This file handles inserting and validating labels in the assembler. It ensures labels are unique, not reserved words, and follow proper format rules.*/

#include "label.h"

/* Insert a label into the symbol table */
int insert_symbol(char *word1,symboles **table_symboles,int *ic,int type,int *count_symboles, Macro *macro)
{
	int there_error = 0;
	int i = 0;

	/*Check maximum label length*/
	if(strlen(word1)   > MAX_LABEL_LENGTH)
	{
		printf("Error: Label length greater than 30 characters\n");
		there_error = 1;
	}

	/*Check if label conflicts with macros or reserved words*/
	if(is_valid_label_macro(word1, macro))
	{
		printf("Error: Invalid label name\n");
		there_error = 1;
	}

	/*Check for duplicate labels*/
	for(i = 0; i < *count_symboles; i++)
	{
		if(strcmp((*table_symboles)[i].name_symbole, word1) == 0)
		{
			printf("Error: Label already exists\n");
			there_error = 1;
		}
	}

	/*Allocate memory for first symbol or expand existing table*/
	if(*count_symboles == 0)
	{
		*table_symboles = malloc(sizeof(symboles));
		if(*table_symboles == NULL)
		{
			printf("Dynamic allocation error\n");
			return 1;
		}
		(*count_symboles) = 1;
	}
	else
	{
		symboles *tmp = realloc((*table_symboles), (*count_symboles + 1) * sizeof(symboles));
		if(tmp == NULL)
		{
			printf("Dynamic space allocation error\n");
			return 1;
		}

		*table_symboles = tmp;/*Update pointer to new memory*/
		(*count_symboles)++;
	}

	/*Set symbol properties*/
	strcpy((*table_symboles)[*count_symboles-1].name_symbole, word1);
	(*table_symboles)[*count_symboles-1].type_ic_or_dc = type;
	(*table_symboles)[*count_symboles-1].address_symbole = *ic;
	(*table_symboles)[*count_symboles-1].ent_ext = 0;
	
	/*Note: IC is NOT incremented here, since label length varies and should be handled externally*/
	return there_error;
}

/* Check if a label is valid considering macros and reserved words */
int is_valid_label_macro(char *word,Macro *macro)
{
	Macro *macro_table = macro;

	/*Check against all macro names*/
	while(macro_table != NULL)
	{
		if(strcmp(word,macro_table->name) == 0)
		{
			return 1;/*Invalid if it matches a macro name*/
		}
		macro_table = macro_table->next_macro;
	}

	/*Check for reserved word*/
	return is_valid_label(word);		
}

/* Check if a label is valid (not a reserved word and only letters/digits) */
int is_valid_label(char *word)
{
	int i = 0;

	/*Check for reserved word*/
	if (is_opcode(word) || is_directive(word) || is_reserved(word) || is_register(word)) 
	{
		fprintf(stderr, "Error, label name \"%s\" is a reserved word\n", word);
		return 1;
	}

	/*First character must be a letter*/
	if(isalpha(word[i]) == 0)
		return 1;
	else 
	{
		/*Remaining characters must be letters or digits*/
		for(i = 0; i < strlen(word) ; i++)
		{
			if(!isalpha(word[i]) && !isdigit(word[i]))
				return 1; 
		}
	}	
	
	return 0;/*Label is valid*/
}

