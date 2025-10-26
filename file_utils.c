/*
 * This file provides utility functions for handling file names 
 * and validating punctuation in assembler source lines.
 *
 * Main responsibilities:
 * 1. File name handling:
 *    - change_file_extension(): replaces or adds a new extension 
 *      to a given file name (e.g., "program.as" → "program.ob").
 *
 * 2. Line validation:
 *    - check_line_punctuation(): verifies that a source line does not 
 *      start with a comma, end with a comma, or contain consecutive commas.
 *    - check_comma(): ensures commas are placed correctly between operands,
 *      including handling special cases like matrix definitions.
 *
 * These functions are mainly used during the assembler’s first pass,
 * when validating source code before generating machine code.
 */


#include "file_utils.h"

char *change_file_extension(char *filename, char *extension)
{
	int len = strlen(filename);
	int base_len;
	const char *dot = strrchr(filename, '.'); /* Looking for the last dot in a file name */
	char *new_name;

	if (dot == NULL)
	{
		base_len = len; /* If there is no dot - take the entire string */
	}
	else
	{
		base_len = dot - filename; /* The length of the name without the extension */
	}

	/* Memory for concatenating base name + extension + terminator */
	new_name = malloc(base_len + strlen(extension) + 1);
	if (!new_name)
	{
		return NULL; /* Assignment check */
	}

	/* Copies the base name*/
	strncpy(new_name, filename, base_len);
	new_name[base_len] = '\0'; /* Verifying string termination*/

	/*Adds the new extension */
	strcat(new_name, extension);

	return new_name;
}



/*Checks the correctness of punctuation in a line.*/
int check_line_punctuation(char *line)
{
	int i = 0;
	char c;
	int bet_com = 0;/* flag: did we just see a comma? */

	/* skip spaces at the start of line */
	while (line[i] != '\0' && isspace((unsigned char)line[i]))
	{
		i++;
	}
	/* The line must not begin with a comma. */
	if (line[i] == ',') 
	{
		fprintf(stderr, "Error: There is a comma at the beginning of a line.\n");
		return 1; 
	}
    
	for (; line[i] != '\0'; i++)
	{
		c = line[i];
        
		/* Check for two consecutive commas */
		if (c == ',')
		{
			if(bet_com)/* two consecutive commas */
			{
				fprintf(stderr, "Error: There are 2 consecutive commas.\n");
				return 1; /* error */
			}
			bet_com = 1;
		}
		else if (!isspace(c))
		{
			bet_com = 0;/* reset flag once non-space and non-comma appears */
		}
	}
	i--;
	while (i >= 0 && isspace((unsigned char)line[i]))
	{
		i--;
	}
	/* The line must not end with a comma. */
	if (i >= 0 && line[i] == ',')
	{
		fprintf(stderr, "Error: There is a comma at the end of a line.\n");
		return 1; /* erorr */
	}
    
	return 0; /* proper line*/
}




int check_comma(char *args)
{
	int expecting_value = 1; /* flag: are we waiting for a value (not a comma)? */
	char *tmp;

	if (args == NULL)
		return 0;

	while (*args)
	{
		/* skip spaces */
		while (*args && isspace(*args))
		args++;

		if (!*args)
			break;

		if (*args == ',')
		{
			if (expecting_value)/* comma without a value before it */
			{
				fprintf(stderr, "Error: Unexpected comma\n");
					return 1;
			}
			expecting_value = 1;/* after comma we expect a value again */
			args++;
		}
		else
		{
			/* matrix operand: skip until matching ']' */
			if (*args == '[' || (isalpha(*args) && strchr(args, '[')))
			{
				int bracket_level = 0;
				/* track nested brackets */
				while (*args)
				{
					if (*args == '[')
						bracket_level++;
					else if (*args == ']')
						bracket_level--;

					args++;

					if (bracket_level == 0)
						break;
				}
				/* skip spaces after ']' */
				while (*args && isspace(*args))
					args++;

				expecting_value = 0;
				continue;
			}

			/* regular operand: skip until space or comma */
			while (*args && !isspace(*args) && *args != ',')
			args++;

			/* check if next non-space character is a comma */
			tmp = args;

			while (*tmp && isspace(*tmp))
			tmp++;
			if (*tmp && *tmp != ',')
			{
				fprintf(stderr, "Error: Missing comma between operands\n");
				return 1;
			}

			expecting_value = 0;
		}
	}

	return 0;
}


