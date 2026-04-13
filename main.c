#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "tokens.h"
int main(int argc, char *argv[])
{
    // checking for exact two arguments including ./a.out(executable file)
    if(argc != 2)
    {
        printf("\033[31mUsage error! Command format: ./a.out <filename.c>\033[0m\n");
        return 0;
    }
    // verifying the file extension or file type
    if(strcmp(strchr(argv[1],'.'),".c")!=0)
    {
        printf("\033[31mError: Input file must be a .c file\033[0m\n");
        return 0;
    }

    FILE *input_file;

    //opening the input file in read mode

    if((input_file = fopen(argv[1],"r")) == NULL)
    {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    // Verify if file is empty
    fseek(input_file,0,SEEK_END);
    if(ftell(input_file) == 0)
    {
        printf("\033[31mError : File is empty\033[0m\n");
        fclose(input_file);
        return 0;
    }
    rewind(input_file);

     skip_and_tokenize(input_file);

    fclose(input_file);
    return 0;
   
}