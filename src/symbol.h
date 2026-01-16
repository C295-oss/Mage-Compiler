#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H


#include <stdlib.h>

typedef enum symbol_type
{
    FUNCTION,
    VARIABLE
};


typedef struct parameter
{
    char* name;
    char* type;
    parameter* next;

} parameter;


typedef struct symbol_table
{
    char* name;
    char* ty;          

    symbol_table* next;
    symbol_type*  symbol_type; 
    parameter*    params;

    int num_params;
    int scope;

} symbol_table;

#endif
