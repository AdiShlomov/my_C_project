#ifndef HELP_FUNCT_PASS_ONE_H
#define HELP_FUNCT_PASS_ONE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "help_tables.h"
#include "structs.h"
#include "cast_and_output.h"
#include "data.h"
#include "file_utils.h"
#include "label.h"

#define MAX_CODE_LINES 156 /* Maximum number of code lines */
#define NUM_OF_OPERANDS_ZERO 0 /* Zero operands operation */
#define NUM_OF_OPERANDS_ONE  1 /* One operand operation */
#define NUM_OF_OPERANDS_TWO 2  /* Two operands operation */

#define ARE_ABSOLUTE 0 /* AER: Absolute */
#define ARE_RELOCATABLE 2 /* AER: Relocatable */
#define ARE_EXTERNAL 1 /* AER: External */

#define OPCODE_SHIFT 6 /* Bit shift for opcode */
#define OPCODE_SRC_SHIFT 4 /* Bit shift for source operand */
#define OPCODE_DST_SHIFT 2 /* Bit shift for destination operand */

#define OP_SRC_REG_SHIFT  6 /* Shift for source register */
#define OP_DST_REG_SHIFT  2 /* Shift for destination register */
#define OP_SRC_SHIFT  2 /* Generic source shift */
#define OP_DST_SHIFT 2 /* Generic destination shift */


/*ENUM representing the possible addressing types
IMMEDIATE- for immediate addressing
DIRECT- for direct addressing
MATRIX- for matrix access addressing
REGISTER- for direct register addressing
INVALID - Invalid number.*/
enum addressing_types{
	IMMEDIATE = 0,
	DIRECT = 1,
	MATRIX = 2,
	REGISTER = 3,
	INVALID = 4
};

extern int current_line_num;  /* Current line number in source file for error reporting */



/*A function that checks the type of address of the operand sent to it.*/
int detect_addressing_type(char *operand);
 
/* Handles an instruction line, encoding the command and its operands */
int handle_instruction(char *command, char *operand_str, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size);

/* Splits a string into up to two operands separated by comma */
int split_operands(char *operand_str, char **op1, char **op2) ;

/* Handles encoding for instructions with two operands */
int handle_two_operands(opcode_table *op, char *op1, char *op2, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size);


/* Handles encoding for instructions with one operand */
int handle_one_operand(opcode_table *op, char *op1, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size);

/* Handles encoding for instructions with zero operands */
int handle_zero_operands(opcode_table *op, coding **code_word, int *ic, int *code_word_size);

/*Adding the main word for encoding which includes the line: encoding the operation, its operands and AER*/
int add_main_word_to_table(char *command, int op1_type, int op2_type, coding **code_word, int *ic, int *code_word_size);

/*A function that adds the 2 operands in the case where I have an operation that accepts 2 operands according to their addressing type to a row  to the instruction encoding table*/
int add_two_operand_to_table(char *op1, char *op2, int op1_type, int op2_type, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size);

/*A function that adds the encoding of one operand that followed an operation that takes one operand to the instruction encoding table.*/
int add_one_operand_to_table(char *op1, int op1_type, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count,int *code_word_size);

/*The actual addition to the table*/
int add_word(coding **code_word, int *ic, unsigned short word_value,int *code_word_size);

/*A function that adds labels to the reference table so that we can repeat them to complete the address for them.*/
int add_to_help_table(fixing_address_label **table, int *count, char *label, int code_index, int addr_type, int line_num);

/*A function that removes spaces from the beginning and end of a word*/
void removing_spaces(char *str);

/*A function that checks whether the operand is syntactically valid, meaning that it is indeed one of the 4 types of dialects and is correct.*/
int is_valid_operand(char *op);

/*A function that checks that the received matrix is valid*/
int is_valid_matrix(char *op);

/*A function that checks if a given operand is a valid matrix of the form: LABEL [ri] [rj], returns 0 if valid, 1 if invalid*/
void skip_spaces(char *str, int *i);

/*The function extracts the two register numbers from a matrix string and enters them into the variables reg1 and reg2.*/
void extract_matrix_registers(char *op, int *reg1, int *reg2);


#endif
