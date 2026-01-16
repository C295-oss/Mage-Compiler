#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H


#include <stdlib.h>
#include "ast.h"

typedef enum symbol_type
{
    FUNCTION,
    VARIABLE
};


typedef struct parameter
{
    char* name;
    type_node* type;
    parameter* next;

} parameter;


typedef struct symbol_table
{
    char* name;
    type_node* type;          

    symbol_table* next;
    symbol_type*  symbol_type; 
    parameter*    params;

    int num_params;
    int scope;

} symbol_table;

#endif
