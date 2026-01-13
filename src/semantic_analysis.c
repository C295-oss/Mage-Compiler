#include "ast.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>


void semantic_analysis_expr(expr_node* e)
{
    if (!e) return;

    switch(e->kind)
    {
        case int_expr:
            assert(e->data.int_val);
            break;
        case double_expr:
            assert(e->data.double_val);
            break;
        case unop_expr:
            assert(e->data.un_ops.val != NULL);
            semantic_analysis_expr(e->data.un_ops.val);
            break;
        case binop_expr:
            assert(e->data.bin_ops.lhs != NULL);
            assert(e->data.bin_ops.rhs != NULL);
            semantic_analysis_expr(e->data.bin_ops.lhs);
            semantic_analysis_expr(e->data.bin_ops.rhs);
            break;
        case name_expr:
            assert(e->data.string_val != NULL);
                
            // TODO: I will need to actually check if this exists
            //       within the symbol table + if local or global
            break;
        case str_expr:
            assert(e->data.string_val != NULL);
            break;
        case void_expr:
            // I don't need to do anything.
            break;
        case function_call_expr:
            printf("semantic_analysis_expr: TODO: Build out functions");    
            assert(0);
            break;
        default:
            printf("semantic_analysis_expr: Dev forgot to implement -_-");
            assert(0);
    }
}

void semantic_analysis_stmts(list* l);

void semantic_analysis_stmt(stmt_node* s)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            assert(s->data.return_stmt != NULL);
            semantic_analysis_expr(s->data.return_stmt);
            break;
        case print_stmt:
            assert(s->data.print_expr_stmt != NULL);
            semantic_analysis_expr(s->data.print_expr_stmt);
            break;
        case if_stmt:
            assert(s->data.if_stmt.cond != NULL);
            assert(s->data.if_stmt.block != NULL);            
            semantic_analysis_expr(s->data.if_stmt.cond);
            semantic_analysis_stmts(s->data.if_stmt.block);
            break;
        case while_stmt:
            assert(s->data.while_stmt.cond != NULL);
            assert(s->data.while_stmt.block != NULL);            
            semantic_analysis_expr(s->data.while_stmt.cond);
            semantic_analysis_stmts(s->data.while_stmt.block);
            break;
        case do_while_stmt:
            assert(s->data.do_while_stmt.cond != NULL);
            assert(s->data.do_while_stmt.block != NULL);            
            semantic_analysis_expr(s->data.do_while_stmt.cond);
            semantic_analysis_stmts(s->data.do_while_stmt.block);
            break;
        case loop_stmt:
            assert(s->data.loop_stmt.cond != NULL);
            assert(s->data.loop_stmt.block != NULL);            
            semantic_analysis_expr(s->data.loop_stmt.cond);
            semantic_analysis_stmts(s->data.loop_stmt.block);
            break;
        case assign_stmt:
            // I should check if this exists
            assert(s->data.assign_stmt.val != NULL);
            assert(s->data.assign_stmt.name != NULL);            
            semantic_analysis_expr(s->data.assign_stmt.val);
            break;
        case loc_var_declare_stmt:
            // I need make it so this does exist.
            assert(s->data.loc_var_declare_stmt.name != NULL);
            assert(s->data.loc_var_declare_stmt.type != NULL);
            assert(s->data.loc_var_declare_stmt.val != NULL);            
            semantic_analysis_expr(s->data.loc_var_declare_stmt.val);
            break;
        case fun_call_stmt:
            printf("semantic_analysis_stmt: TODO: Build out functions");    
            assert(0);
            break;
        default:
            printf("semantic_analysis_stmt: Dev forgot to implement -_-");
            assert(0);   
    }
}

void semantic_analysis_stmts(list* l)
{
    if (l == NULL) return;

    semantic_analysis_stmt(l->value);
    semantic_analysis_stmts(l->next);
}

void semantic_analysis(program* p)
{
    // semantic_analysis_functions(p->program_block);
    semantic_analysis_stmts(p->program_block);
}
