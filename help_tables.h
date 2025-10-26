#ifndef HELP_TABLES_H
#define HELP_TABLES_H

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

/*There is a maximum of 16 opcode operations, so we will define an array of size 16*/
#define OPCODE_COUNT 16 
/*There is a maximum of 5 directive operations, so we will define an array of size 5*/
#define DIRECTIVE_COUNT 5
/*There are 8 registers.*/
#define NUM_OF_REGISTERS 8


#define OPCODES_COUNT (sizeof(OPCODES) / sizeof(OPCODES[0]))/* Macro to calculate number of elements in the OPCODES array */


/* Structure representing an opcode instruction name: instruction name as string (e.g., "mov") opcode: numeric opcode value count_operand: number of operands the instruction accepts */
typedef struct{
	char *name;
	int opcode;
	int count_operand;
}opcode_table;

/*Checking whether a command is invalid*/
opcode_table *find_opcode_struct(char *command);

/*Checking if a string is an operation instruction (opcode)*/
int is_opcode(char *name);

/*Checking if a string is a directive*/
int is_directive(char *name);

/*Gets the name of a macro and checks whether it macro or macroend.*/
int is_reserved(char *name);

/*Gets a name and checks if it matches the name of a register*/
int is_register(char *name);

/*A function that checks whether there is a space or comma between the command name or data name and the other operands.*/
char *detect_missing_space(char *word, int *has_comma);


#endif
