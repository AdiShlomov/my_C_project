#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH	 82 /* Maximum length of a line in the source file */
#define MAX_LABEL_LENGTH 30 /* Maximum length of a label */
#define MEMORY_START_ADDRESS 100/*Describes the number at which the memory address begins.*/

/* Constants to indicate type of memory segment or symbol */
#define CODE 0  /* Instruction segment */
#define DATA 1 /* Data segment */
#define ENTRY 1 /* Entry symbol */
#define EXTERN 2 /* External symbol */

typedef struct{
	int code_index; /*Index in the encoding array (the codeword in the first pass)*/
	char label_name[MAX_LABEL_LENGTH + 1]; /*Name of the label to be corrected*/ 
	int line_num; /*Line number in the original source file*/

}fixing_address_label;

/*The symbol structure that contains the symbol name, which can be up to the largest line length (82). It also contains whether it is an instruction or data and its address in assembler memory.*/
typedef struct{
	char name_symbole[MAX_LINE_LENGTH];
	int type_ic_or_dc;
	int address_symbole;
	int ent_ext;

}symboles;

/*The table contains the data and an address for each data character represented by its ASCII code.*/
typedef struct{
	int dc_address_data;
	int value_data;
}symboles_data;

typedef struct{
	int address;/*Memory address of the code word*/
	unsigned short word; /*Encoded instruction or data*/
}coding;

typedef struct{
	char *name; /*Name of entry or extern symbol*/
	int line_num;  /*Line number in the .am file where defined */
} entry_extern;

#endif
