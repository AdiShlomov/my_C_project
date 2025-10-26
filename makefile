

assembler: assembler.o help_tables.o file_utils.o parser_macro.o free_tables.o cast_and_output.o data.o intermediate_pass.o  label.o pass_one.o pass_two.o help_funct_pass_one.o
	gcc -ansi -pedantic -Wall -g assembler.o help_tables.o file_utils.o parser_macro.o free_tables.o cast_and_output.o data.o intermediate_pass.o  label.o pass_one.o pass_two.o help_funct_pass_one.o -o assembler

assembler.o: assembler.c parser_macro.h file_utils.h free_tables.h cast_and_output.h data.h help_tables.h intermediate_pass.h label.h pass_one.h pass_two.h help_funct_pass_one.h structs.h
	gcc -ansi -pedantic -Wall -g -c assembler.c

help_tables.o: help_tables.c help_tables.h
	gcc -ansi -pedantic -Wall -g -c help_tables.c

file_utils.o: file_utils.c file_utils.h parser_macro.h help_tables.h
	gcc -ansi -pedantic -Wall -g -c file_utils.c

parser_macro.o: parser_macro.c parser_macro.h help_tables.h file_utils.h
	gcc -ansi -pedantic -Wall -g -c parser_macro.c

free_tables.o: free_tables.c free_tables.h help_tables.h parser_macro.h
	gcc -ansi -pedantic -Wall -g -c free_tables.c

cast_and_output.o: cast_and_output.c cast_and_output.h file_utils.h structs.h
	gcc -ansi -pedantic -Wall -g -c cast_and_output.c

data.o: data.c data.h file_utils.h structs.h label.h
	gcc -ansi -pedantic -Wall -g -c data.c

intermediate_pass.o: intermediate_pass.c intermediate_pass.h structs.h
	gcc -ansi -pedantic -Wall -g -c intermediate_pass.c

label.o: label.c label.h structs.h help_tables.h parser_macro.h
	gcc -ansi -pedantic -Wall -g -c label.c

pass_one.o: pass_one.c pass_one.h file_utils.h help_tables.h  help_funct_pass_one.h intermediate_pass.h pass_two.h data.h pass_two.h free_tables.h structs.h
	gcc -ansi -pedantic -Wall -g -c pass_one.c

pass_two.o: pass_two.c pass_two.h help_funct_pass_one.h cast_and_output.h data.h structs.h
	gcc -ansi -pedantic -Wall -g -c pass_two.c

help_funct_pass_one.o: help_funct_pass_one.c help_funct_pass_one.h structs.h help_tables.h cast_and_output.h data.h file_utils.h label.h
	gcc -ansi -pedantic -Wall -g -c help_funct_pass_one.c

clean:
	rm -f *.o assembler




