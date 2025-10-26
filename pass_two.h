#ifndef PASS_TWO_H
#define PASS_TWO_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "help_funct_pass_one.h"
#include "cast_and_output.h"
#include "data.h"
#include "structs.h"
#include "label.h"


#define ARE_MASK 0x3 /*bitmask for selecting the ARE bits in a code word*/ 
#define ADDRESS_MASK 0x3FC /*bitmask for selecting the address bits in a code word*/
#define AER_SHIFT 2 /*number of bits to shift the address to its correct position in the code word*/


/*file_pass_two: goes through all unresolved labels, finds their addresses in the symbol table, updates the corresponding code word with the address and ARE type (External or Relocatable), and then writes the final object, entry, and extern files.*/
int file_pass_two(char *basename, symboles *table_symbles, int count_symboles, symboles_data *table_data, int dc, coding *code_word, int ic, fixing_address_label *fixing_help_table, int fix_count);



#endif

