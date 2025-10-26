#ifndef INTERMEDIATE_PASS_H
#define INTERMEDIATE_PASS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "structs.h"


/* The function process_pending_symbols updates the symbol table after the first pass. It adds correct addresses to symbols and marks labels as ENTRY or EXTERN. It also prints errors if an ENTRY or EXTERN label is missing or conflicts occur. */
void process_pending_symbols(symboles *symbol_table, int count_symboles, entry_extern **entry_table, int count_entry, entry_extern **extern_table, int count_extern, int ic);

#endif
