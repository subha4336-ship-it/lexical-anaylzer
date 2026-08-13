#include "lexer.h"
#include<stdio.h>
int main()
{
    FILE *fptr;
    fptr = fopen("input_test.txt","r");
    if(fptr==NULL)
    {
        printf("Error in file opening\n");
        return 0;
    }
    lexical_analyzer(fptr);
    fclose(fptr);
    return 0;

}
