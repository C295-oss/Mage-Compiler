#include "semantic_type_checking.h"


type_node* semantic_type_check_expr(expr_node* e, symbol_table* functions, symbol_table* global, symbol_table* local)
{
    printf("semantic_type_check_expr\n");

    if (!e) return NULL;

    switch(e->kind)
    {
        case int_expr:
            printf("int\n");
            return IntTypeNode();
        case double_expr:
            printf("double\n");
            return DoubleTypeNode();
        case str_expr:
            printf("str\n");
            return StrTypeNode();
        case void_expr:
            printf("void\n");
            return VoidTypeNode();
        case unop_expr:
            printf("unop\n");
            return semantic_type_check_expr(e->data.un_ops.val, functions, global, local);

        case binop_expr:
            {
                printf("binop_expr\n");
                type_node* res_lhs = semantic_type_check_expr(e->data.bin_ops.lhs, functions, global, local);
                type_node* res_rhs = semantic_type_check_expr(e->data.bin_ops.rhs, functions, global, local);

                assert(res_lhs == res_rhs);
                return res_lhs;
            }
        case name_expr:
            {    
                printf("name_expr - %s\n", e->data.string_val);
                symbol_table* sym;
                if ((sym = get_symbol(local, e->data.string_val)) == NULL)
                {
                    sym = get_symbol(global, e->data.string_val);
                }

                if (sym == NULL)
                {
                    fprintf(stderr, "Error: Undefined variable '%s'\n", e->data.string_val);
                    return NULL;
                }

                printf("symbol->type - %d\n", sym->type);
                return sym->type;
            }    
        case function_call_expr:
            {
                printf("function_call_expr\n");
                symbol_table* sym = get_symbol(functions, e->data.function_call.name);

                // Checking the types each argument in the function call

                parameter* actual = sym->params;
                list* expected = e->data.function_call.args;
                
                while (actual && expected)
                {
                    param* p = (param*)expected->value;
                    assert(actual->type == p->type);

                    expected = expected->next;
                    actual = actual->next;
                }
                assert(actual == NULL && expected == NULL);
                return sym->type;
            }
        default:
            // TODO: ADD AN ERROR CODE
            assert(0);
    }
}

void semantic_type_check_stmts(list* l, symbol_table* functions, symbol_table* global, symbol_table* local);

void semantic_type_check_stmt(stmt_node* s, symbol_table* functions, symbol_table* global, symbol_table* local)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            {
                assert(local != NULL); // returning from function    
                type_node* res = semantic_type_check_expr(s->data.return_stmt, functions, global, local);

                if (res != IntTypeNode() && res != DoubleTypeNode() && res != StrTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                break;
            }
        case print_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.print_expr_stmt, functions, global, local);
                char* ty = TypeToString(res);

                // Should be able to print everything except void
                if (strcmp(ty, "void") == 0)
                {
                    // TODO: Make an error message
                    assert(0);
                }
                break;
            }
        case if_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.if_stmt.cond, functions, global, local);
                
                semantic_type_check_stmts(s->data.if_stmt.block, functions, global, local);
                break;
            }
        case while_stmt:
            {    
                type_node* res = semantic_type_check_expr(s->data.while_stmt.cond, functions, global, local);
                
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.while_stmt.block, functions, global, local);
                break;
            }
        case do_while_stmt:
            {
                type_node* res = semantic_type_check_expr(s->data.do_while_stmt.cond, functions, global, local);
                if (res != IntTypeNode())
                {
                    // TODO: Make an error message
                    assert(0);
                }
                semantic_type_check_stmts(s->data.do_while_stmt.block, functions, global, local);
                break;
            }
        case loop_stmt:
            {
                printf("loop_stmt\n");


                type_node* res = semantic_type_check_expr(s->data.loop_stmt.cond, functions, global, local);
                printf("type_node* res - %s\n", res->kind);

                if (res == NULL)
                {
                    fprintf(stderr, "Error: Invalid loop condition\n");
                    assert(0);
                }
                
                // Compare the KIND, not the pointer
                if (res->kind != int_type && res->kind != double_type)
                {
                    printf("Error: Loop condition must be numeric, got %s\n", TypeToString(res));
                    assert(0);
                }
                
                semantic_type_check_stmts(s->data.loop_stmt.block, functions, global, local);
                break;

                // type_node* res = semantic_type_check_expr(s->data.loop_stmt.cond, functions, global, local);
                // if (res != IntTypeNode() && res != DoubleTypeNode())
                // {

                //     printf("Managable - %s\n", TypeToString(res));
                //     printf("%s\n", s->data.loop_stmt.cond->data.string_val);
                //     // TODO: Make an error message
                //     assert(0);
                // }
                // semantic_type_check_stmts(s->data.loop_stmt.block, functions, global, local);
                // break;
            }
        case assign_stmt:
            // I should check if this exists
            semantic_type_check_expr(s->data.assign_stmt.val, functions, global, local);
            break;
        case loc_var_declare_stmt:
            {
                type_node* expected = s->data.loc_var_declare_stmt.type;
                type_node* actual = semantic_type_check_expr(s->data.loc_var_declare_stmt.val, functions, global, local);
                
                printf("loc_var_declare_stmt : %s\n", TypeToString(actual));

                if (actual != expected)
                {
                    printf("loc_var_declare_stmt : we fucked up");
                    assert(0);
                }
                break;
            }
        case fun_call_stmt:
            printf("fun_call_stmt\n");
            symbol_table* symbol = get_symbol(functions, s->data.fun_call_stmt.name);
            assert(symbol->type->kind == void_type);
            break;

        default:
            printf("semantic_type_check_stmt: Dev forgot to implement -_-");
            assert(0);   
    }
}

void semantic_type_check_stmts(list* l, symbol_table* functions, symbol_table* global, symbol_table* local)
{
    if (l == NULL) return;

    semantic_type_check_stmt(l->value, functions, global, local);
    semantic_type_check_stmts(l->next, functions, global, local);
}


void semantic_type_check_function(fuction_node* f, symbol_table* functions, symbol_table* variables)
{
    symbol_table* local_variables = NULL;
    semantic_type_check_stmts(f->local_stmts, functions, variables, local_variables);
}


void semantic_type_check_functions(list* l, symbol_table* functions, symbol_table* variables)
{
    if (l == NULL) return;

    list* temp = l;
    while (temp != NULL)
    {
        semantic_type_check_function((fuction_node*)temp->value, functions, variables);
        temp = temp->next;
    }
}


void semantic_type_check(program* p, symbol_table** functions, symbol_table** variables)
{
    semantic_type_check_functions(p->program_block, *functions, *variables);
    semantic_type_check_stmts(p->program_block, *functions, *variables, NULL);
}
