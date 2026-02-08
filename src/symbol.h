#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H


#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include "ast.h"

typedef enum symbol_type
{
    FUNCTION,
    VARIABLE
};


typedef struct parameter parameter;
typedef struct parameter
{
    char* name;
    type_node* type;
    parameter* next;

} parameter;


typedef struct symbol_table symbol_table;
typedef struct symbol_table
{
    char* name;
    type_node* type;          

    symbol_table* next;
    enum symbol_type*  symbol_ty; 
    parameter*    params;

    int num_params;
    int scope;

} symbol_table;


void add_symbol(symbol_table* table, symbol_table* member);
symbol_table* get_symbol(symbol_table* table, char* name);
int symbol_present(symbol_table* table, char* name);


#endif
