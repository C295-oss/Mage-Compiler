#include "semantic_type_checking.h"


type_node* semantic_type_check_expr(expr_node* e, symbol_table* functions, symbol_table* variables)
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
            semantic_type_check_expr(e->data.un_ops.val, functions, variables);
            break;
        case binop_expr:
            {
                type_node* res_lhs = semantic_type_check_expr(e->data.bin_ops.lhs, functions, variables);
                type_node* res_rhs = semantic_type_check_expr(e->data.bin_ops.rhs, functions, variables);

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

void semantic_type_check_stmts(list* l, symbol_table* functions, symbol_table* variables);

void semantic_type_check_stmt(stmt_node* s, symbol_table* functions, symbol_table* variables)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.return_stmt, functions, variables);

                if (res != IntTypeNode() || res != DoubleTypeNode() || res != StrTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                break;
            }
        case print_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.print_expr_stmt, functions, variables);

                // if (res != IntTypeNode() || res != DoubleTypeNode() || res != StrTypeNode())
                // {
                //     // TODO: Make an error message
                //     assert(0);
                // }
                break;
            }
        case if_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.if_stmt.cond, functions, variables);
                
                semantic_type_check_stmts(s->data.if_stmt.block, functions, variables);
                break;
            }
        case while_stmt:
            {    
                type_node* res = semantic_type_check_expr(s->data.while_stmt.cond, functions, variables);
                
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.while_stmt.block, functions, variables);
                break;
            }
        case do_while_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.do_while_stmt.cond, functions, variables);
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.do_while_stmt.block, functions, variables);
                break;
            }
        case loop_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.loop_stmt.cond, functions, variables);
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.loop_stmt.block, functions, variables);
                break;
            }
        case assign_stmt:
            // I should check if this exists
            semantic_type_check_expr(s->data.assign_stmt.val, functions, variables);
            break;
        case loc_var_declare_stmt:
            // I need make it so this does exist.
            semantic_type_check_expr(s->data.loc_var_declare_stmt.val, functions, variables);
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

void semantic_type_check_stmts(list* l, symbol_table* functions, symbol_table* variables)
{
    if (l == NULL) return;

    semantic_type_check_stmt(l->value, functions, variables);
    semantic_type_check_stmts(l->next, functions, variables);
}

void semantic_type_check(program* p, symbol_table* functions, symbol_table* variables)
{
    // semantic_type_check_functions(p->program_block);
    semantic_type_check_stmts(p->program_block, functions, variables);
}
