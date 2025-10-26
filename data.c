#include "data.h"

int handle_directive(char *command, char *line, symboles_data **table_data, int *dc,
			entry_extern **entry_table, int *count_entry,
			entry_extern **extern_table, int *count_extern,
			symboles **table_symboles, int *count_symboles,
			int line_num)
{


	char to_fill; /*current character from line */
	int i = 0; /*position in line */
	int there_error = 0; /*flag: if error detected becomes 1 */
	int address; /*used for extern labels insertion */
	if(line == NULL)
	{
		printf("Error: Empty line after definition\n");
		return 1;
	}

	if(strcmp(command,".data") == 0)
	{
		int num = 0; /*current number being built */
		int negative = 0;/*is the current number negative? */
		int in_num = 0;/*are we inside a number (digits already started)? */
		if(check_comma(line)!=0)
		{
			return 1;
		}
		while(line[i]  != '\0')
		{
			to_fill = line[i];
			if(isspace(to_fill))
			{
				i++;
				continue;
			}
			else if(to_fill == ',')
			{
				if(negative)
					num = num*-1;

			if(num > MAX_10BIT_SIGNED || num < MIN_10BIT_SIGNED)/*overflow check for 10-bit signed*/
			{
				printf("Error: Overflow, value %d too large\n", num);
				there_error = 1;
			}

				if(fill(table_data,dc,num) == 1)
				{
					printf("Error inserting character into data table\n");
					there_error = 1;
					i++;
					continue;
				}
				/*reset state for next number */
				in_num = 0;
				negative = 0;
				num = 0;
				i++;        /* הוסף גם כאן*/
				continue;

			}
			else if(isdigit(to_fill) || to_fill == '-')
			{
				if(to_fill == '-')
					negative = 1;

				else if(in_num)
					num = num*10 + (to_fill - '0');

				else
				{
					num = to_fill-'0';
					in_num = 1;
				}
			}
			else
			{
				printf("Error: Invalid character\n");
				there_error = 1;
				i++;
				continue;
			}

			i++;
		}
		if(in_num)
		{
			if(negative)
				num *= -1;

			if(num > MAX_10BIT_SIGNED || num < MIN_10BIT_SIGNED)/*Checking that the number does not exceed the 10-bit range*/
			{
				printf("Error: Overflow, value %d too large\n", num);
				there_error = 1;
			}

			if(fill(table_data,dc,num) == 1)
			{
				printf("Error inserting character into data table\n");
				there_error = 1;

			}
		}
			
	 	
	}
	if(strcmp(command,".string") == 0)
	{
		int in_string = 0; /*flag: true once " found*/

		int len = strlen(line)-1;
		i = 0;

		/*trim spaces from end */
		while(len >= 0 && isspace(line[len]))
		{
			len--;
		}
		if(len < 0 || line[len] != '\"')
		{
			printf("Error: String does not end in quotes\n");
			there_error = 1;

		}
		while(line[i] != '\0')
		{
			if(!in_string)
			{
				if(isspace(line[i]))
				{
					i++;
					continue;
				}
				else if(line[i] == '\"')
				{
					in_string = 1;
					i++;
					continue;
				}
				else
				{
					printf("Error: .string must begin with quotation mark (\")\n");
					there_error = 1;
					i++;
					continue;
				}
			}
			else
			{
				if(line[i] == '\"')
				{
					if(i == len)
						break;
			
					if(fill(table_data,dc,line[i]) == 1)
					{
						printf("Error inserting character into data table\n");
						there_error = 1;
					}
				}
			
				else
				{
					if(fill(table_data,dc,line[i]) == 1)
					{
						printf("Error inserting character into data table\n");
						there_error = 1;
					}
				}
				i++;
			}
		}
		if(fill(table_data,dc,'\0') == 1)/*append string terminator*/
		{
			printf("Error inserting character into data table\n");
			there_error = 1;

		}
	}
	if(strcmp(command,".mat") == 0)
	{
		int num = 0;/*The final value to save*/
		int negative = 0;/*Is the number negative?*/
		int in_num = 0;/*Are we holding in the middle of counting a number?*/
		int row = 0, col = 0;/*Rows, columns*/
		int count_val = 0;/*Counts values, to check whether they meet the limit.*/
		int within = DONE;/*Are we in a bracket?, [ -1 , ] 1, [ -2, ]  0*/
		int row_neg = 0;/*flag: Negative column*/
		int col_neg = 0;/*flag: Negative column*/

		i = 0;
		while(line[i]  != '\0')
		{

			if(isspace(line[i]))
			{
				if(within == END_ROW)
				{
					printf("Error: There is a whitespace between the array definition concatenations.\n");
					there_error = 1;
					i++;
					continue;
				}
				i++;
				continue;
			}
			else if(line[i] == '[')
			{
				if(within == DONE)
					within = IN_ROW ;
				else if (within == END_ROW)
					within = IN_COL;
				else
				{
					printf("Error: The [ bracket is out of place.\n");
					there_error = 1;
					i++;
					continue;
				}	
			}
			else if(line[i] == ']')
			{
				if(within == IN_ROW )
					within = END_ROW;
				else if (within == IN_COL)
					within = DONE;
				else
				{
					printf("Error: The ] bracket is out of place.\n");
					there_error = 1;
					i++;
					continue;
				}
			}
			else if(within == IN_ROW )
			{
				if(line[i] == '-' && row == 0)
				{
					row_neg = 1;
				}
				else if(isdigit(line[i]))
				{
					row = row*10 + line[i] - '0';
				}
				else if(isspace(line[i]))
				{
				}
				else
				{
					printf("Error: Invalid character\n");
					there_error = 1;
					i++;
					continue;
				}
			}
			else if(within == IN_COL)
			{
				if(line[i] == '-' && col == 0)
				{
					col_neg = 1;
				}
				else if(isdigit(line[i]))
				{
					col = col*10 + line[i] - '0';
				}
				else if(isspace(line[i]))
				{
				}
				else
				{
					printf("Error: Invalid character\n");
					there_error = 1;
					i++;
					continue;
				}
			}
			else if(line[i] == ',')
			{
				if(negative)
					num = num*-1;
				if(fill(table_data,dc,num) == 1)
					return 1;
				in_num = 0;
				negative = 0;
				num = 0;
				count_val++;
			}
			else if(isdigit(line[i]) || line[i] == '-')
			{
				if(line[i] == '-')
					negative = 1;

				else if(in_num)
					num = num*10 + (line[i] - '0');

				else
				{
					num = line[i]-'0';
					in_num = 1;
				}
			}
			else
			{
				printf("Error: Invalid character\n");
				there_error = 1;
				i++;
				continue;
			}

			i++;
		}
		if(in_num)
		{
			if(negative)
				num *= -1;

/*check range*/
			if(num < MIN_10BIT_SIGNED || num > MAX_10BIT_SIGNED)/*Checking that the number does not exceed the 10-bit range*/
			{
				printf("Error: Value %d out of allowed range (-512..511)\n", num);
				there_error = 1;
			}

			if(fill(table_data,dc,num) == 1)
			{
				printf("Error inserting character into data table\n");
				there_error = 1;

			}
			count_val++;	
		}
		
		if(count_val > row*col)
		{
			printf("Error: Too many data values for matrix size %dx%d\n", row, col);
			there_error = 1;
		}
		else if(count_val < row*col && count_val > 0)
		{
			int missing = row*col - count_val;
			for(i = 0; i < missing; i++)
			{
				if(fill(table_data, dc, 0) == 1)
				{
					printf("Error inserting 0 into data table\n");
					there_error = 1;
					break;
				}
			}
		}
 
		if(row == 0 || col == 0)
		{
    			printf("Error: Invalid matrix position M[0][0] or zero-size matrix\n");
    			there_error = 1;
		}

		if(row_neg == 1 || col_neg == 1)
		{
			printf("Error: Negative column defined.\n");
			there_error = 1;
		}
		if(count_val == 0)
		{

			for(i = 0; i < row*col ; i++)
			{
				if(fill(table_data,dc,0) == 1)
				{
					printf("Error inserting character into data table\n");
					there_error = 1;				}

			}
		}
		
	}

	if(strcmp(command,".entry") == 0 || strcmp(command,".extern") == 0)
	{
		char label[MAX_LINE_LENGTH]; /*buffer for label name */
		int j = 0;
		i = 0;
		while(isspace(line[i]))
			i++;
		while(!isspace(line[i]) && line[i] != '\0')
		{
			label[j] = line[i];
			j++;
			i++;
		}
		label[j] = '\0';
		while(isspace(line[i]))
			i++;
		if(line[i] != '\0')
		{
			printf("Error: More than one label name was defined after entry\\extern.\n");
			there_error = 1;

		}
		if(is_valid_label(label))
		{
			printf("Error: Invalid label name\n");
			there_error = 1;
		}
		if(strcmp(command,".entry") == 0)
		{
			if(fill_entry(entry_table, count_entry, label, line_num) != 0)
			{
				printf("Error defining label\n");
				there_error = 1;

			}
		}
		else if(strcmp(command,".extern") == 0)
		{
           
			if(fill_extern(extern_table, count_extern, label, line_num) != 0)
			{
				printf("Error defining extern label\n");
				there_error = 1;
			}

		
			else
			{
				address = 0;
				if(insert_symbol(label, table_symboles, &address, EXTERN, count_symboles, NULL) != 0)
				{
					printf("Error inserting extern label \"%s\" into symbol table\n", label);
					there_error = 1;
				}
			}


		}
	}	

	return there_error;
}

int fill(symboles_data **table_data, int *dc, int value)
{
	if(*table_data == NULL)
	{
		*table_data = malloc(sizeof(symboles_data));
		if(*table_data == NULL)
			return 1;
	}
	else
	{
		/* try to enlarge table by one more symboles_data slot */
		symboles_data *tmp = realloc(*table_data, (*dc+1)*sizeof(symboles_data));
		if(tmp == NULL)
		{
			return 1;
		}
		*table_data = tmp;		
	}
	
	/* save the data at current data-counter index */
	(*table_data)[*dc].dc_address_data = *(dc);
	(*table_data)[*dc].value_data = value;

	/* increment data counter */
	(*dc)++;

	return 0;
}



int fill_entry(entry_extern **table, int *count, char *name, int line_num)
{
	/* allocate one more entry_extern slot */
	entry_extern *tmp = realloc(*table, (*count + 1) * sizeof(entry_extern));
	if (!tmp) 
		return 1;
	*table = tmp;
	
	/* allocate memory for label name string */
	(*table)[*count].name = malloc(strlen(name)+1);
	if (!(*table)[*count].name) 
		return 1;

	/* copy label name into table */
	strcpy((*table)[*count].name, name);
	(*table)[*count].line_num = line_num;

	/* increase entry counter */
	(*count)++;

	return 0;
}

int fill_extern(entry_extern **table, int *count, char *name, int line_num)
{
	/* allocate one more entry_extern slot */
	entry_extern *tmp = realloc(*table, (*count + 1) * sizeof(entry_extern));
	if (!tmp) 
		return 1;
	*table = tmp;

	/* allocate memory for label name string */
	(*table)[*count].name = malloc(strlen(name)+1);
	if (!(*table)[*count].name) 
		return 1;

	/* copy extern label name and line number */
	strcpy((*table)[*count].name, name);
	(*table)[*count].line_num = line_num;

	/* increase extern counter */
	(*count)++;

	return 0;
}

