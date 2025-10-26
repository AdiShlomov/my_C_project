#ifndef CAST_AND_OUTPUT_H
#define CAST_AND_OUTPUT_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_utils.h"
#include "structs.h"

/* 
 * This header defines constants and functions used for converting
 * assembler output into the required base-4 encoding format and 
 * for writing the final output files (.ob, .ent, .ext).
 */

/* Characters used to represent base-4 digits in the project */
#define BASE4_DIGIT_0 'a'
#define BASE4_DIGIT_1 'b'
#define BASE4_DIGIT_2 'c'
#define BASE4_DIGIT_3 'd'

/* Maximum representable value in 10 bits (2^10 = 1024) */
#define NUM_ACCESS_FOR_TEN_BITS 1024

/* String size limits for formatted addresses and words */
#define MAX_ADDRESS_CHAR 5 
#define MAX_WORD_CHAR 6

/* Constants used for bit masking and shifting in base-4 conversion */
#define MASK 0x3
#define SHIFT_RIGHT 2
#define BASE_FOUR 4



/* Write the .ob file with all the instructions and data */
void write_file_ob(char *basename, coding *code_table, int ic, symboles_data *data_table, int dc);

/* Write the .ent file with all the ENTRY labels */
void write_file_ent(char *basename, symboles *table_symbols, int count);

/* Write the .ext file with all the EXTERN labels */
void write_file_ext(char *basename, symboles *table_symbols, int count, fixing_address_label *help_table, int help_count);

/* Decide if we even need to create .ent or .ext files */
void check_and_write_files(char *basename, symboles *table_symbles, int count_symboles, fixing_address_label *fixing_help_table, int fix_count);

/* Convert IC/DC counter into base-4 letters */
void ic_dc_to_base4(int val, char *out);

/* Convert a regular int into base-4 string, fixed size */
void int_to_base4(int val, int num_digits, char *out);

/* Convert a short (16-bit) into base-4 string, fixed size */
void short_to_base4(unsigned short val, int num_digits, char *out) ;

#endif
