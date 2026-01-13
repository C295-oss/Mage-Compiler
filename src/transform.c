#include "ast.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>


void transform_expr(expr_node* e)
{
    if (!e) return;

    switch(e->kind)
    {
        case int_expr:
            break;
        case double_expr:
            break;
        case unop_expr:
            break;
        case binop_expr:
            break;
        case name_expr:
            break;
        case str_expr:
            break;
        case void_expr:
            break;
        case function_call_expr:
            break;
        default:
            printf("transform_expr: Dev forgot to implement -_-");
            assert(0);
    }
}

void transform_stmts(list* l);

void transform_stmt(stmt_node* s)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            break;
        case if_stmt:
            break;
        case while_stmt:
            break;
        case do_while_stmt:
            break;
        case loop_stmt:
            break;
        case assign_stmt:
            break;
        case loc_var_declare_stmt:
            break;
        case fun_call_stmt:
            break;
        default:
            assert(0);   
    }
}

void transform_stmts(list* l)
{
    if (l == NULL) return;

    transform_stmt(l->value);
    transform_stmts(l->next);
}

void transform(program* p)
{
    transform_stmts(p->program_block);
}
