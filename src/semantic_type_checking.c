#include "ast.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>


type_node* semantic_type_check_expr(expr_node* e)
{
    if (!e) return NULL;

    switch(e->kind)
    {
        case int_expr:
            return StrTypeNode();
        case double_expr:
            return DoubleTypeNode();
        case str_expr:
            return StrTypeNode();
        case void_expr:
            // I don't need to do anything.
            return VoidTypeNode();
        case unop_expr:
            semantic_type_check_expr(e->data.un_ops.val);
            break;
        case binop_expr:
            {
                type_node* res_lhs = semantic_type_check_expr(e->data.bin_ops.lhs);
                type_node* res_rhs = semantic_type_check_expr(e->data.bin_ops.rhs);

                assert(res_lhs == res_rhs);
                break;
            }
        case name_expr:
            // TODO: I will need to actually check if this exists
            //       within the symbol table + if local or global
            break;
        case function_call_expr:
            printf("semantic_type_check_expr: TODO: Build out functions");    
            assert(0);
            break;
        default:
            printf("semantic_type_check_expr: Dev forgot to implement -_-");
            assert(0);
    }
}

void semantic_type_check_stmts(list* l);

void semantic_type_check_stmt(stmt_node* s)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.return_stmt);

                if (res != IntTypeNode() || res != DoubleTypeNode() || res != StrTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                break;
            }
        case print_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.print_expr_stmt);

                // if (res != IntTypeNode() || res != DoubleTypeNode() || res != StrTypeNode())
                // {
                //     // TODO: Make an error message
                //     assert(0);
                // }
                break;
            }
        case if_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.if_stmt.cond);
                
                semantic_type_check_stmts(s->data.if_stmt.block);
                break;
            }
        case while_stmt:
            {    
                type_node* res = semantic_type_check_expr(s->data.while_stmt.cond);
                
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.while_stmt.block);
                break;
            }
        case do_while_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.do_while_stmt.cond);
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.do_while_stmt.block);
                break;
            }
        case loop_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.loop_stmt.cond);
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.loop_stmt.block);
                break;
            }
        case assign_stmt:
            // I should check if this exists
            semantic_type_check_expr(s->data.assign_stmt.val);
            break;
        case loc_var_declare_stmt:
            // I need make it so this does exist.
            semantic_type_check_expr(s->data.loc_var_declare_stmt.val);
            break;
        case fun_call_stmt:
            printf("semantic_type_check_stmt: TODO: Build out functions");    
            assert(0);
            break;
        default:
            printf("semantic_type_check_stmt: Dev forgot to implement -_-");
            assert(0);   
    }
}

void semantic_type_check_stmts(list* l)
{
    if (l == NULL) return;

    semantic_type_check_stmt(l->value);
    semantic_type_check_stmts(l->next);
}

void semantic_type_check(program* p)
{
    // semantic_type_check_functions(p->program_block);
    semantic_type_check_stmts(p->program_block);
}
