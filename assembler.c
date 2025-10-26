/*
We just wanted to thank you so much for your guidance, patience, and support throughout the semester. We enjoyed studying with you!
Enjoy the review:) 
*/

#include <stdio.h>
#include "parser_macro.h"
#include "file_utils.h"
#include "free_tables.h"
#include "cast_and_output.h"
#include "data.h"
#include "help_tables.h"
#include "intermediate_pass.h"
#include "label.h"
#include "pass_one.h"
#include "pass_two.h"
#include "help_funct_pass_one.h"
#include "structs.h"

/*The file receives files, for each file it checks whether the macros are valid, if so it performs macro expansion in the file with the .am extension otherwise it moves to the next file*/
int main(int argc, char *argv[])
{


	Macro *macro_table = NULL;
	int i;
	/* If no files were given on the command line, exit early */
	if (argc < 2)
	{
		printf("No files found.\n");
		return 1;
	}

	/* Iterate over each input file provided in the arguments */
	for (i = 1; i < argc; i++) 
	{
		int error = 0;
		/* Check integrity of the file and expand macros */
		if (file_integrity_check(argv[i],&macro_table) != 0) 
		{
			printf("Skipping file %s due to errors.\n", argv[i]);
        		continue;
		}
		
		if(error)
		{
			printf("There is an error in the file %s and therefore no output files were created.",argv[i]);
			continue;
		}
		/* Perform first pass of the assembler */
		if(file_pass_one(argv[i],macro_table) != 0)
		{
			continue;
		}
	}
	
	/* Free all dynamically allocated memory used for macros */
	if(free_all(macro_table))
		return 1;
	
	return 0;

}


