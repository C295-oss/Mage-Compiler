#include "symbol.h"

int symbol_present(symbol_table* table, char* name)
{
    symbol_table* temp = table;
    
    while (temp)
    {
        if (strcmp(temp->name, name) == 0)
        {
            return 1;
        }

        temp = temp->next;
    }
    return 0;
}


symbol_table* get_symbol(symbol_table* table, char* name)
{
    symbol_table* temp = table;
    
    while (temp)
    {
        if (strcmp(temp->name, name) == 0)
        {
            return temp;
        }

        temp = temp->next;
    }
    return NULL;
}


void add_symbol(symbol_table* table, symbol_table* member)
{
    member->next = NULL;
    
    if (table == NULL)
    {
        table = member;
        return;
    }

    symbol_table* temp = table;
    
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = member;
}
