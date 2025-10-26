#ifndef PASS_ONE_H
#define PASS_ONE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "file_utils.h"
#include "help_tables.h"

#include "help_funct_pass_one.h"
#include "intermediate_pass.h"
#include "pass_two.h"
#include "data.h"
#include "pass_two.h"
#include "structs.h"
#include "free_tables.h"


/**A general function that receives the .am file, goes through it to ensure there are no errors using additional functions and files, and also sends the rows for validation and insertion into tables.*/
int file_pass_one(char *basename, Macro *macro);


#endif
