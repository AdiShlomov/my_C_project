/* Helper tables and functions for the assembler's first pass. Defines opcodes, directives, registers, and validation utilities*/

#include "help_tables.h"

/*Instruction table(opcode)*/
char *opcodes[OPCODE_COUNT] = 
{
	"mov", "cmp", "add", "sub", "lea",
	"clr", "not", "inc", "dec",
	"jmp", "bne", "jsr",
	"red", "prn",
	"rts", "stop"
};
/*Directive table*/
char *directives[DIRECTIVE_COUNT] = 
{
	".data", ".string", ".mat", ".entry", ".extern"
};


/* Struct table containing opcode info: name, code, and number of operands */
opcode_table OPCODES[] = 
{
	{"mov", 0, 2},
	{"cmp", 1, 2},
	{"add", 2, 2},
	{"sub", 3, 2},
	{"lea", 4, 2},
	{"clr", 5, 1},
	{"not", 6, 1},
	{"inc", 7, 1},
	{"dec", 8, 1},
	{"jmp", 9, 1},
	{"bne", 10, 1},
	{"jsr", 11, 1},
	{"red", 12, 1},
	{"prn", 13, 1},
	{"rts", 14, 0},
	{"stop", 15, 0}
};

/*Regusters table*/
char *registers[NUM_OF_REGISTERS] = 
{
	"r0","r1","r2","r3","r4","r5","r6","r7"
};

/* Finds opcode struct by command name */
opcode_table *find_opcode_struct(char *command) 
{
	int i;
	for (i = 0; i < OPCODES_COUNT; i++) 
	{
		if (strcmp(OPCODES[i].name, command) == 0) 
		{
			return &OPCODES[i];
		}
	}
	return NULL; 
}



/*A function that checks if name is a directive*/
int is_opcode(char *name) 
{
	int i;
	for (i = 0; i < OPCODE_COUNT; i++) 
	{
		if (strcmp(name, opcodes[i]) == 0)
			return 1;
	}
	return 0;
}


/*A function that checks if name is a directive*/
int is_directive(char *name) 
{
	int i;
	for (i = 0; i < DIRECTIVE_COUNT; i++) 
	{
		if (strcmp(name, directives[i]) == 0)
			return 1;
	}
	return 0;
}
/*A function that checks if name is a reserved_word*/
int is_register(char *name) 
{
	int i;
	for (i = 0; i < NUM_OF_REGISTERS; i++) /*Checks if it is a register*/
	{
		if (strcmp(name, registers[i]) == 0)
			return i+1;
	}
	return 0;
}

/*A function that checks if name is a reserved_word*/
int is_reserved(char *name) 
{
	if(strcmp(name, "mcro") == 0 || strcmp(name, "mcroend") == 0) /*Checks if it is a macro or macroend*/
	{
		return 1;
	}
	return 0;
}

/* Detects missing space after an opcode or directive Returns the matched opcode/directive if missing space found, otherwise NULL. Sets has_comma to 1 if a comma follows immediately. */
char *detect_missing_space(char *word, int *has_comma)
{
	int i, len;
	*has_comma = 0;/*Used to indicate if there is an extra comma after the command name.*/

	/* Check opcodes */
	for (i = 0; i < OPCODE_COUNT; i++) 
	{
		len = strlen(opcodes[i]);
		if (strncmp(word, opcodes[i], len) == 0) 
		{
			if (word[len] == ',') 
			{
				/* Found a comma immediately after the opcode */
				*has_comma = 1;
				return opcodes[i];
			} 
			else if (word[len] != '\0') 
			{
				/* The word continues without a space (missing space) */
				return opcodes[i];
			} 
			else 
			{
				/* Opcode is correctly formatted */
				return NULL;
			}
		}
	}

	/* Check directives */
	for (i = 0; i < DIRECTIVE_COUNT; i++) 
	{
		len = strlen(directives[i]);
		if (strncmp(word, directives[i], len) == 0) 
		{
			if (word[len] == ',') 
			{
				/* Found a comma immediately after the directive */
				*has_comma = 1;
				return directives[i];
			} 
			else if (word[len] != '\0') 
			{
				/* The word continues without a space (missing space) */
				return directives[i];
			} 
			else 
			{
				/* Directive is correctly formatted */
				return NULL;
			}
		}
	}

	/* The word does not start with a legal opcode or directive */
	return NULL;
}

