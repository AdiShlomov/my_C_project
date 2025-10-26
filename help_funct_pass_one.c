/*This file contains functions that handle encoding of assembly instructions into machine code. It processes instructions with zero, one, or two operands, validates operands and addressing types, splits operands from input strings, encodes registers, immediates, and matrices, and keeps track of labels that need to be fixed in the second pass (fixing table). Main functions: handle_instruction, handle_two_operands, handle_one_operand, handle_zero_operands, add_main_word_to_table, add_two_operand_to_table, add_one_operand_to_table, add_word, add_to_help_table, detect_addressing_type */


#include "help_funct_pass_one.h"


int handle_instruction(char *command, char *operand_str, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size)
{
	char *op1 = NULL; /*first operand after split*/
	char *op2 = NULL; /*second operand after split*/
	int count_opcode; /*number of operands found*/
	int there_error = 0; /*flag for errors in this instruction*/

	opcode_table *op = find_opcode_struct(command);/*looks up opcode info struct*/

	if (!op) 
	{
		fprintf(stderr, "Invalid command: %s\n", command);
		return 1;
	}

	if(operand_str != NULL && check_comma(operand_str) != 0)
		return 1; 

	count_opcode = split_operands(operand_str, &op1, &op2);
	/* Return error if too many operands provided (syntax error). */

	if (count_opcode  == -1) /*more than two operands -> syntax error*/
	{
		fprintf(stderr, "Error: Too many operands for command '%s'\n", op->name);
		return 1;
	}
	
	/* Return error if too few operands provided */
	if (count_opcode  < op->count_operand) 
	{
		fprintf(stderr, "Error: Missing operand(s) for command '%s'\n", op->name);
		return 1;
	}

	/* Return error if operand count differs from instruction's requirement (optional, mostly for mismatch) */
	if (count_opcode  > op->count_operand) 
	{
		fprintf(stderr, "Error: Command '%s' requires %d operands, but %d were given\n", op->name, op->count_operand, count_opcode);
		return 1;
	}

	/*Dispatch to proper handler based on operand count*/
	if (op->count_operand == NUM_OF_OPERANDS_TWO) 
	{
		if(handle_two_operands(op, op1, op2, code_word, ic, fixing_help_table, fix_count, code_word_size))
			there_error = 1;
	} 
	else if (op->count_operand == NUM_OF_OPERANDS_ONE) 
	{
		/*If the command has one operand, call the handler for one operand*/
		if(handle_one_operand(op, op1, code_word, ic, fixing_help_table, fix_count, code_word_size))
			there_error = 1;/*Set error flag if function returns error*/
	} 
	else if (op->count_operand == 0) 
	{
		/*If the command has no operands, handle as zero operands*/
		if(handle_zero_operands(op, code_word, ic, code_word_size))
			there_error = 1;

	}

	return there_error; /*Return 1 if any error occurred*/

}


int handle_two_operands(opcode_table *op, char *op1, char *op2, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size)
{

	int op1_type;/*Type of the first operand (IMMEDIATE, DIRECT, MATRIX, REGISTER, INVALID)*/
	int op2_type; /*Type of the second operand*/
	if (!op1 || !op2)
	{
		/*If one or both operands are missing, print error*/
		fprintf(stderr, "Error: Missing operand(s) for command '%s'\n", op->name);
		return 1;
	}

	op1_type = detect_addressing_type(op1);/*Determine operand type*/
	op2_type = detect_addressing_type(op2);

	if(op1_type == IMMEDIATE)/*Check if first operand is an immediate number*/
	{
		int j = 1;
		if(op1[j] == '-')/*Skip negative sign*/
			j++;
		while(op1[j])
		{	
			if(!isdigit(op1[j]))/*Check all characters are digits*/
			{
				printf("Error: Numeric value is not a number\n");
				return 1;
			}
			j++;
		}
	}
	if(op2_type == IMMEDIATE)/*Same check for second operand*/
	{
		int j = 1;
		if(op2[j] == '-')
			j++;
		while(op2[j])
		{	
			if(!isdigit(op2[j]))
			{
				printf("Error: Numeric value is not a number\n");
				return 1;
			}
			j++;
		}
	}
	
	if (is_valid_operand(op1) != 0 || is_valid_operand(op2) != 0) 
	{
		return 1;/*One of the operands was invalid.*/
	}

	/*Specific checks for different two-operand commands*/
	if (strcmp(op->name, "mov") == 0 || strcmp(op->name, "add") == 0 || strcmp(op->name, "sub") == 0)
	{
		if (op1_type == INVALID || op2_type == INVALID || op2_type == IMMEDIATE)
		{
			fprintf(stderr, "Error: Invalid address for command '%s'\n", op->name);
 			return 1;
		}
	} 
	else if (strcmp(op->name, "cmp") == 0) 
	{
		if (op1_type == INVALID || op2_type== INVALID)
		{
			fprintf(stderr, "Error: Invalid address for command '%s'\n", op->name);
			return 1;
		}
		

	} 
	else if (strcmp(op->name, "lea") == 0) 
	{
		/*LEA command requires source to be DIRECT or MATRIX, destination DIRECT/MATRIX/REGISTER*/
 		if (op1_type != DIRECT && op1_type != MATRIX) 
		{
			fprintf(stderr, "Error: Source must be direct or matrix\n");
			return 1;
		}
		if (op2_type != DIRECT && op2_type != MATRIX && op2_type != REGISTER) 
		{
			fprintf(stderr, "Error: Target must be a  direct or matrix or register\n");
			return 1;
		}
	}


    /* Add main word (opcode + addressing mode bits)*/
	if (add_main_word_to_table(op->name, op1_type, op2_type, code_word, ic, code_word_size) != 0) 
	{
		fprintf(stderr, "Failed to add main word\n");
		return 1;
	}

    /* Add the operand words for the two operands*/
	if (add_two_operand_to_table(op1, op2, op1_type, op2_type, code_word, ic, fixing_help_table, fix_count, code_word_size) != 0) 
	{
		fprintf(stderr, "Failed to add operand words\n");
		return 1;
	}

	return 0;
}


int handle_one_operand(opcode_table *op, char *op1, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size)
{
	int op1_type;

	if (!op1)
	{
		fprintf(stderr, "Error: Missing operand for command '%s'\n", op->name);
		return 1;
	}

	op1_type = detect_addressing_type(op1);

	if(op1_type == IMMEDIATE)/*Check immediate operand*/
	{
		int j = 1;
		if(op1[j] == '-')
			j++;
		while(op1[j])
		{    
			if(!isdigit(op1[j]))
			{
				printf("Error: Numeric value is not a number\n");
				return 1;
			}
			j++;
		}
	}

	if (is_valid_operand(op1) != 0) 
	{
		return 1;/*the operands invalid.*/
	}

	/*Valid operand types for different commands*/
	if (strcmp(op->name, "clr") == 0 || strcmp(op->name, "not") == 0 ||
        strcmp(op->name, "inc") == 0 || strcmp(op->name, "dec") == 0 ||
        strcmp(op->name, "jmp") == 0 || strcmp(op->name, "bne") == 0 ||
        strcmp(op->name, "jsr") == 0 || strcmp(op->name, "red") == 0)
	{
		if (op1_type != DIRECT && op1_type != MATRIX && op1_type != REGISTER)
		{
			fprintf(stderr, "Error: Invalid addressing for command '%s'\n", op->name);
			return 1;
		}
	}

	else if (strcmp(op->name, "prn") == 0)
	{    
		if(op1_type == INVALID)
		{
			fprintf(stderr, "Error: Invalid addressing for command '%s'\n", op->name);
			return 1;
		}
	}        
	else
	{
		/*Any other command is unexpected*/
		fprintf(stderr, "Error: Unexpected command with one operand: '%s'\n", op->name);
		return 1;
	}

    /*  Add main word (opcode + addressing mode) */
	if (add_main_word_to_table(op->name, 0, op1_type , code_word, ic, code_word_size) != 0)    
	{
		fprintf(stderr, "Failed to add main word\n");
		return 1;
	}

    /* Add operand word */
	if (add_one_operand_to_table(op1, op1_type, code_word, ic, fixing_help_table, fix_count, code_word_size) != 0) 
	{
		fprintf(stderr, "Failed to add operand words\n");
		return 1;
	}

	return 0;
}

int handle_zero_operands(opcode_table *op, coding **code_word, int *ic, int *code_word_size)
{
	return add_main_word_to_table(op->name, NUM_OF_OPERANDS_ZERO, NUM_OF_OPERANDS_ZERO, code_word, ic, code_word_size);
}


int add_main_word_to_table(char *command, int op1_type, int op2_type, coding **code_word, int *ic, int *code_word_size)
{
	unsigned short word = 0;
	opcode_table *op = find_opcode_struct(command);
	if (!op) return 1;/*not sure we naad that mybee to delete*/

	word |= (op->opcode << OPCODE_SHIFT);/*opcode*/
	word |= (op1_type << OPCODE_SRC_SHIFT);/*source*/
	word |= (op2_type << OPCODE_DST_SHIFT);/*dest*/
	word |= ARE_ABSOLUTE;/*ARE = 00 (ABSOLUTE)*/

	return add_word(code_word, ic, word, code_word_size);
	
}

int add_two_operand_to_table(char *op1, char *op2, int op1_type, int op2_type, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count, int *code_word_size)
{
	unsigned short word = 0;
	int reg_index1, reg_index2;
	if (op1_type == REGISTER && op2_type == REGISTER) 
	{
		reg_index1 = is_register(op1) - 1;
		reg_index2 = is_register(op2) - 1;

		word |= (reg_index1 << OP_SRC_REG_SHIFT);/*source register*/
		word |= (reg_index2 << OP_DST_REG_SHIFT );  /*dest register*/
		word |= ARE_ABSOLUTE;
		if(add_word(code_word, ic, word,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
		return 0;
	}
	
	/*Handle each operand type (IMMEDIATE, REGISTER, MATRIX, LABEL) Operand 1*/
	if (op1_type == IMMEDIATE)/*First operand encoding*/
	{
		int val = atoi(op1 + 1); /*skip # until we get the number*/
		word = (val << OP_SRC_SHIFT);/*shift left to leave room for ARE*/
		word |= ARE_ABSOLUTE;
		if(add_word(code_word, ic, word,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
	} 
	else if (op1_type == REGISTER) 
	{
		reg_index1 = is_register(op1) - 1;
		word = (reg_index1 << OP_SRC_REG_SHIFT);
		word |= ARE_ABSOLUTE;
		if(add_word(code_word, ic, word,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
	}
	else if (op1_type == MATRIX) 
	{
		int r1, r2;
		unsigned short reg_word = 0;

        
		if (add_to_help_table(fixing_help_table, fix_count, op1, *ic, MATRIX, current_line_num) != 0)/*Add label to fixing table for later resolution */
		{
			fprintf(stderr, "Failed to add operand 1 to fixing table\n");
			return 1;
		}

       
		if (add_word(code_word, ic, 0, code_word_size)) 
		{
			printf("Assignment error");
 			return 1;
		}

        
		extract_matrix_registers(op1, &r1, &r2);/*get register numbers from operand

*/

		reg_word |= (r1 << OP_SRC_REG_SHIFT); 
		reg_word |= (r2 << OP_DST_REG_SHIFT);
		reg_word |= ARE_ABSOLUTE;

		if (add_word(code_word, ic, reg_word, code_word_size)) 
		{
			printf("Assignment error");
			return 1;
		}
	}

	else 
	{
		if (add_to_help_table(fixing_help_table, fix_count, op1, *ic, op1_type, current_line_num) != 0) {
			fprintf(stderr, "Failed to add operand 1 to fixing table\n");
			return 1;
		}


		if(add_word(code_word, ic, 0,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
	}
	
	if (op2_type == IMMEDIATE)/*Encoding second operand*/ 
	{
		int val = atoi(op2 + 1);
		word = 0;
		word = (val << OP_DST_SHIFT);
		word |= ARE_ABSOLUTE;
		if(add_word(code_word, ic, word,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
	}
	else if (op2_type == REGISTER) 
	{
		reg_index2 = is_register(op2) - 1;
		word = (reg_index2 << OP_DST_REG_SHIFT);
		if(add_word(code_word, ic, word,code_word_size))
		{
			printf("Assignment error");
			return 1;
		}
	}
	else if (op2_type == MATRIX) 
	{
		int r1, r2;
		unsigned short reg_word = 0;

        
		if (add_to_help_table(fixing_help_table, fix_count, op2, *ic, MATRIX, current_line_num) != 0)/*מוסיפים את הלייבל לטבלת התיקונים */
		{
			fprintf(stderr, "Failed to add operand 2 to fixing table\n");
			return 1;
		}

       
		if (add_word(code_word, ic, 0, code_word_size)) /* מוסיפים מילה ריקה למעבר הראשון */ 
		{
			printf("Assignment error");
 			return 1;
		}

        
		extract_matrix_registers(op2, &r1, &r2);/*מוציאים את הרגיסטרים מהאופרנד */

		reg_word |= (r1 << OP_SRC_REG_SHIFT); /*בונים מילה עם שני הרגיסטרים */
		reg_word |= (r2 << OP_DST_REG_SHIFT);
		reg_word |= ARE_ABSOLUTE;

		if (add_word(code_word, ic, reg_word, code_word_size)) 
		{
			printf("Assignment error");
			return 1;
		}
	}
	else 
	{
		if (add_to_help_table(fixing_help_table, fix_count, op2, *ic, op2_type, current_line_num) != 0) 
		{
			fprintf(stderr, "Failed to add operand 2 to fixing table\n");
			return 1;
		}
		if(add_word(code_word, ic, 0,code_word_size)) /*We will temporarily enter 0*/
		{
			printf("Assignment error");
			return 1;
		}
	}
	return 0;
}



int add_one_operand_to_table(char *op1, int op1_type, coding **code_word, int *ic, fixing_address_label **fixing_help_table, int *fix_count,int *code_word_size)
{
	unsigned short word = 0;
	int reg_index1;

	if (op1_type == IMMEDIATE) /* Encoding for immediate operand */
	{
		int val = atoi(op1 + 1); /*Skip '#' and convert string to integer */
		word = (val << OP_DST_SHIFT); /* Place value in destination bits */
		word |= ARE_ABSOLUTE;

		if(add_word(code_word, ic, word,code_word_size))
		{
			return 1;
		}
	}
	else if (op1_type == REGISTER)/*Operand is a register*/
	{
		reg_index1 = is_register(op1) - 1; /* Get register index 0-7 */
		word = (reg_index1 << OP_DST_REG_SHIFT);/*Encode in destination register bits*/
		word |= ARE_ABSOLUTE;/*Absolute*/
		if(add_word(code_word, ic, word,code_word_size))
		{
			return 1;
		}
	}
	else if (op1_type == MATRIX) /*Operand is a matrix*/
	{
		int r1, r2;
		unsigned short reg_word = 0;

        	/*Add label to fixing table for later resolution*/
		if (add_to_help_table(fixing_help_table, fix_count, op1, *ic, MATRIX, current_line_num) != 0)
		{
			fprintf(stderr, "Failed to add operand 1 to fixing table\n");
			return 1;
		}

       
		if (add_word(code_word, ic, 0, code_word_size)) /* Add placeholder for first pass */ 
		{
			printf("Assignment error");
 			return 1;
		}

        
		extract_matrix_registers(op1, &r1, &r2);/*Get the two register numbers from the operand*/
		reg_word |= (r1 << OP_SRC_REG_SHIFT); /*Place first register in source bits*/
		reg_word |= (r2 << OP_DST_REG_SHIFT);/*Place second register in destination bits*/
		reg_word |= ARE_ABSOLUTE;

		if (add_word(code_word, ic, reg_word, code_word_size)) 
		{
			printf("Assignment error");
			return 1;
		}
	}
	else /*Operand is a label or unresolved reference*/
	{
		if (add_to_help_table(fixing_help_table, fix_count, op1, *ic, op1_type, current_line_num) != 0) 
		{
			fprintf(stderr, "Failed to add operand to fixing table\n");
			return 1;
		}
		if(add_word(code_word, ic,0,code_word_size)) /*Placeholder word, to be fixed in second pass*/
		{
			return 1;
		}
	}

	return 0;
}


int add_word(coding **code_word, int *ic, unsigned short word_value,int *code_word_size)
{
	if(*code_word == NULL)/*First allocation*/
	{
		*code_word = malloc(sizeof(coding));
		if(*code_word == NULL)
		{
			printf("Assignment error\n");
			return 1;
		}
	(*code_word_size) = 1;
	}	

	else /*Reallocate to expand array*/
	{
		coding *tmp = realloc(*code_word, (*code_word_size +1)*sizeof(coding));
		if(tmp == NULL)
		{
			printf("Assignment error\n");
			return 1;
		}
		*code_word = tmp;
	(*code_word_size)++;
	}

	/*Fill the word at current index*/
	(*code_word)[*ic].address = *ic;
	(*code_word)[*ic].word = word_value;
	(*ic)++;

	return 0;
}


int add_to_help_table(fixing_address_label **table, int *count, char *label, int code_index, int addr_type, int line_num)
{
	fixing_address_label *tmp;
	char name_of_label[MAX_LABEL_LENGTH + 1];

	/* Extract only label name if operand is a matrix (exclude [rX][rY])*/
	if (addr_type == MATRIX) 
	{
		int i = 0;
		while (label[i] != '\0' && label[i] != '[' && i < MAX_LABEL_LENGTH) 
		{
			name_of_label[i] = label[i];
			i++;
		}
		name_of_label[i] = '\0';
	} 
	else 
	{
		strncpy(name_of_label, label, MAX_LABEL_LENGTH);
		name_of_label[MAX_LABEL_LENGTH] = '\0';
	}

	if (*table == NULL) /*First allocation
*/
	{
		tmp = malloc(sizeof(fixing_address_label));
		if (!tmp) 
		{
			fprintf(stderr, "Error: malloc failed in add_to_help_table\n");
			return 1;
		}
		*table = tmp;
	} 
	else /*Reallocate for additional entry*/
	{
		tmp = realloc(*table, (*count + 1) * sizeof(fixing_address_label));
		if (!tmp) 
		{
			fprintf(stderr, "Error: realloc failed in add_to_help_table\n");
			return 1;
		}
		*table = tmp;
	}

	/*Fill table entry*/
	strncpy((*table)[*count].label_name, name_of_label, MAX_LABEL_LENGTH);
	(*table)[*count].label_name[MAX_LABEL_LENGTH] = '\0';
	(*table)[*count].code_index = code_index;
	(*table)[*count].line_num = line_num;/*Save the line number*/

	(*count)++;

	return 0;
}

int is_valid_operand(char *op) 
{
	if (!op)/*if op empty this maens its null */ 
	{
		return 0;
	}

	if (op[0] == '#') /*Immediate operand*/
	{
		char *num = op + 1; /*Skip '#' character*/
   		if (*num == '+' || *num == '-')/*Skip optional sign
*/
		{
			num++;
		}
		if (*num == '\0' || !isdigit(*num)) /*Must have at least one digit*/
		{
			fprintf(stderr, "Error: Invalid immediate: %s\n", op);
			return 1;
		}
		return 0;
	}

	if (strchr(op, '[')) /*Matrix operand*/
	{
		if(is_valid_matrix(op) != 0)
		{
			fprintf(stderr, "Error: Invalid matrix: %s\n", op);
			return 1;
		}
		return 0;

	}

	if(op[0] == 'r') /*Register operand*/
	{
		if(is_register(op) == 0) 
		{
			fprintf(stderr, "Error: Invalid register: %s\n", op);
			return 1;
		}
		return 0;
	}


	if (is_valid_label(op)==0) /* Direct label*/
	{
		return 0;
	}

	fprintf(stderr, "Error: Unrecognized operand type: %s\n", op);
	return 1;

}


/*This function takes a string with operands separated by commas and splits it into up to two operands. It sets pointers to these operands and returns how many operands were found. If there are more than two operands, it returns -1 to indicate an error.*/
int split_operands(char *operand_str, char **op1, char **op2) 
{
	int count = 0;
	char *token = NULL;
	*op1 = NULL;
	*op2 = NULL;

	if (operand_str == NULL)/*No operands*/
	{
		return 0;
	}

	removing_spaces(operand_str);/*Trim spaces*/
	if (strlen(operand_str) == 0) /*Empty after trim
*/
		return 0;


	token = strtok(operand_str, ",");
	if (token == NULL)
	{
		return 0;
	}

	*op1 = token;
	removing_spaces(*op1);/*Cleaning extra spaces from first operand*/ 
	count++;


	token = strtok(NULL, ",");/*Check second operand*/
	if (token != NULL) 
	{
		*op2 = token;
		removing_spaces(*op2);/*Clean up extra spaces from second operand if present*/  
		count++;
		/*Check if more operands exist (error)*/
		token = strtok(NULL, ",");
		if (token != NULL)
		{
			return -1;
		}
	}

	return count;
}

/*Removes leading and trailing spaces in-place using memmove*/
void removing_spaces(char *str)
{
    char *start = str, *end;

    while (isspace(*start)) start++; /*Skip leading spaces*/
    end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) *end-- = '\0';/*Remove trailing spaces*/
    memmove(str, start, strlen(start) + 1);/*Shift trimmed string to start*/

}

int detect_addressing_type(char *operand)
{
	if (!operand) 
		return INVALID;
	if (operand[0] == '#') 
		return IMMEDIATE;
	if (strchr(operand, '[')) 
		return MATRIX;
	
	if (is_register(operand) != 0) 
		return REGISTER;
	if (is_valid_label(operand) == 0) 
		return DIRECT;

	return INVALID;
}


int is_valid_matrix(char *op)
{
	char name_of_label[MAX_LABEL_LENGTH+1];/*We will define 1 more for the string terminator*/
	int i = 0;

	/*Extract label name before '['*/
	while(op[i] != '\0' && op[i] != '[' && i < MAX_LABEL_LENGTH) 
	{
		name_of_label[i] = op[i];
		i++;
	}
	name_of_label[i] = '\0';/*String terminator*/ 

	if(is_valid_label(name_of_label) != 0) 
	{
		fprintf(stderr, "Error: Invalid label name in matrix: %s\n", name_of_label);
		return 1;
	}

	/*Check first register*/
	if(op[i] != '[') 
	{
		fprintf(stderr, "Error: Missing opening bracket after matrix name.\n");
		return 1;
	}
	i++;
	skip_spaces(op, &i);
	if(op[i] != 'r' || op[i + 1] < '0' || op[i + 1] > '7') 
	{
		fprintf(stderr, "Error: Expected register like rx (X between 0-7) '['.\n");
		return 1;
	}
	i+=2;


	skip_spaces(op, &i);
	if (op[i] != ']') 
	{
		fprintf(stderr, "Error: Expected closing bracket for first register.\n");
		return 1;
	}
	i++; 

	/*Check second register*/
	if(op[i] != '[') 
	{
		fprintf(stderr, "Error: Missing second opening bracket.\n");
		return 1;
	}
	i++;
	skip_spaces(op, &i);
	if(op[i] != 'r' || op[i + 1] < '0' || op[i + 1] > '7') 
	{
		fprintf(stderr, "Error: Expected second register like ry (Y between 0-7) after '['.\n");
		return 1;
	}
	i+=2;

	skip_spaces(op, &i);
	if (op[i] != ']') 
	{
		fprintf(stderr, "Error: Expected closing bracket for second register.\n");
		return 1;
	}
	i++; 
	skip_spaces(op, &i);
	if (op[i] != '\0') 
	{
		fprintf(stderr, "Error: Extra text after matrix operand.\n");
		return 1;
	}
        return 0;
}

/*Advances index over spaces in a string*/
void skip_spaces(char *str, int *i) 
{
	while (str[*i] != '\0' && isspace(str[*i])) 
	{
		(*i)++;
	}
}

void extract_matrix_registers(char *op, int *reg1, int *reg2) 
{
	int i;
	
	i = 0;
	skip_spaces(op, &i);

	while(op[i] != '[') 
		i++; /* Skip label name */
	i++; /* Skip first '[' */
	skip_spaces(op, &i);

	*reg1 = op[i + 1] - '0'; /* rX assumed */
	i += 2; /* Skip rX */
	skip_spaces(op, &i);
	i++; /* Skip first ']' */

	skip_spaces(op, &i);
	i++; /* Skip second '[' */
	skip_spaces(op, &i);

	*reg2 = op[i + 1] - '0'; /* rY assumed */
}


