#include "semantic_analysis.h"


char* name_mangle(char*name, int num_params, enum symbol_type type)
{
    char* mangled_name = malloc(256);
    sprintf(mangled_name, "%s_%d_%d", name, num_params, type);
    return mangled_name;
}


void semantic_analysis_expr(expr_node* e, symbol_table* functions, symbol_table* global, symbol_table* local)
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
            semantic_analysis_expr(e->data.un_ops.val, functions, global, local);
            break;
        case binop_expr:
            assert(e->data.bin_ops.lhs != NULL);
            assert(e->data.bin_ops.rhs != NULL);
            semantic_analysis_expr(e->data.bin_ops.lhs, functions, global, local);
            semantic_analysis_expr(e->data.bin_ops.rhs, functions, global, local);
            break;
        case name_expr:
            assert(e->data.string_val != NULL);

            if (symbol_present(local, e->data.string_val) == 0)
            {
                if (symbol_present(global, e->data.string_val) == 0)
                {
                    assert(0);
                }
            }
            break;
        case str_expr:
            assert(e->data.string_val != NULL);
            break;
        case void_expr:
            // I don't need to do anything.
            break;
        case function_call_expr:
            assert(symbol_present(functions, e->data.function_call.name) != 0);
            
            int arg_count = 0;
            list* temp_actual = e->data.function_call.args;
            list* temp_expected = (list*)get_symbol(functions, e->data.function_call.name);
            
            while (temp_actual && temp_expected)
            {
                arg_count++;

                temp_actual = temp_actual->next;
                temp_expected = temp_expected->next;
            }

            assert(temp_actual == NULL && temp_expected == NULL);

            break;
        default:
            printf("semantic_analysis_expr: Dev forgot to implement -_-");
            assert(0);
    }
}

void semantic_analysis_stmts(list* l, symbol_table* functions, symbol_table* global_vars, symbol_table* local_variables);

void semantic_analysis_stmt(stmt_node* s, symbol_table* functions, symbol_table* global, symbol_table* local)
{
    if (!s) return;

    switch(s->kind)
    {
        case return_stmt:
            assert(local != NULL); // returning from function
            assert(s->data.return_stmt != NULL);
            
            semantic_analysis_expr(s->data.return_stmt, functions, global, local);
            break;
        case print_stmt:
            assert(s->data.print_expr_stmt != NULL);
            semantic_analysis_expr(s->data.print_expr_stmt, functions, global, local);
            break;
        case if_stmt:
            assert(s->data.if_stmt.cond != NULL);
            assert(s->data.if_stmt.block != NULL);            
            semantic_analysis_expr(s->data.if_stmt.cond, functions, global, local);
            semantic_analysis_stmts(s->data.if_stmt.block, functions, global, local);
            break;
        case while_stmt:
            assert(s->data.while_stmt.cond != NULL);
            assert(s->data.while_stmt.block != NULL);            
            semantic_analysis_expr(s->data.while_stmt.cond, functions, global, local);
            semantic_analysis_stmts(s->data.while_stmt.block, functions, global, local);
            break;
        case do_while_stmt:
            assert(s->data.do_while_stmt.cond != NULL);
            assert(s->data.do_while_stmt.block != NULL);            
            semantic_analysis_expr(s->data.do_while_stmt.cond, functions, global, local);
            semantic_analysis_stmts(s->data.do_while_stmt.block, functions, global, local);
            break;
        case loop_stmt:
            assert(s->data.loop_stmt.cond != NULL);
            assert(s->data.loop_stmt.block != NULL);            
            semantic_analysis_expr(s->data.loop_stmt.cond, functions, global, local);
            semantic_analysis_stmts(s->data.loop_stmt.block, functions, global, local);
            break;
        case assign_stmt:
            // I should check if this exists
            assert(s->data.assign_stmt.val != NULL);
            assert(s->data.assign_stmt.name != NULL);

            if (symbol_present(local, s->data.assign_stmt.name) == 0)
            {
                if(symbol_present(global, s->data.assign_stmt.name) == 0)
                {
                    assert(0);
                }
            }
            
            semantic_analysis_expr(s->data.assign_stmt.val, functions, global, local);
            break;
        case loc_var_declare_stmt:
            {
                assert(s->data.loc_var_declare_stmt.name != NULL);
                assert(s->data.loc_var_declare_stmt.type != NULL);
                assert(s->data.loc_var_declare_stmt.val != NULL);
                assert(symbol_present(local, s->data.loc_var_declare_stmt.name) == 0);

                // Adding variable to local symbol table
                
                symbol_table* new_var = (symbol_table*)calloc(1, sizeof(symbol_table)); // (symbol_table*)malloc(sizeof(symbol_table));
                new_var->symbol_ty = VARIABLE;
                new_var->name = s->data.loc_var_declare_stmt.name;
                new_var->type = s->data.loc_var_declare_stmt.type;
                new_var->scope = 1; // Local scope
                new_var->next = NULL;

                add_symbol(local, new_var);

                printf("DEBUG: Added variable '%s' with type kind=%d, type=%s\n", 
                    new_var->name, 
                    new_var->type ? new_var->type->kind : -1,
                    TypeToString(new_var->type));
                
                
                semantic_analysis_expr(s->data.loc_var_declare_stmt.val, functions, global, local);
                break;
            }
        case fun_call_stmt:
            {
                assert(s->data.fun_call_stmt.name != NULL);
                assert(symbol_present(functions, s->data.fun_call_stmt.name) != 0);

                int arg_count = 0;
                list* temp_actual = s->data.fun_call_stmt.args;
                list* temp_expected = (list*)get_symbol(functions, s->data.fun_call_stmt.name);
                
                while (temp_actual && temp_expected)
                {
                    arg_count++;

                    temp_actual = temp_actual->next;
                    temp_expected = temp_expected->next;
                }

                assert(temp_actual == NULL && temp_expected == NULL);
                break;
            }
        default:
            printf("semantic_analysis_stmt: The dev messed up. -_-\n");
            assert(0);   
    }
}


void semantic_analysis_stmts(list* l, symbol_table* functions, symbol_table* global_vars, symbol_table* local_variables)
{
    if (l == NULL) return;

    semantic_analysis_stmt(l->value, functions, global_vars, local_variables);
    semantic_analysis_stmts(l->next, functions, global_vars, local_variables);
}


parameter* semantic_analysis_parameters(list* params)
{
    if (params == NULL) return NULL;

    list* temp = params;

    parameter* head = NULL;
    parameter* tail = NULL;

    while (temp) 
    {
        param* p = (param*)temp->value;
        parameter* new_p = (parameter*)malloc(sizeof(parameter));

        new_p->name = p->name;
        new_p->type = p->type;
        new_p->next = NULL;
    
        if (head == NULL) 
            head = new_p;
        else 
            tail->next = new_p;
        
        tail = new_p;
        temp = temp->next;
    }

    return head;
}


void semantic_analysis_function(fuction_node* f, symbol_table* functions, symbol_table* variables)
{
    printf("semantic_analysis_function");
    
    assert(f != NULL);
    assert(f->local_stmts != NULL);
    assert(symbol_present(functions, f->name) == 0); // TODO: Introduce name mangling

    printf("asserts finished");

    symbol_table* new_func = (symbol_table*)calloc(1, sizeof(symbol_table));
    symbol_table* local_variables = (symbol_table*)calloc(1, sizeof(symbol_table));
    
    new_func->symbol_ty = FUNCTION;
    new_func->name = f->name;
    new_func->type = f->return_type;
    new_func->scope = 0; // Global scope

    printf("declared new_func");
    semantic_analysis_stmts(f->local_stmts, functions, variables, local_variables);

    printf("got statements");

    new_func->params = semantic_analysis_parameters(f->args);
    add_symbol(functions, new_func);

    printf("symbol added");

}


void semantic_analysis_functions(list* l, symbol_table* functions, symbol_table* variables)
{
    if (l == NULL) return;

    list* temp = l;
    while (temp != NULL)
    {
        fuction_node* f = (fuction_node*)temp->value;
        semantic_analysis_function(f, functions, variables);
        temp = temp->next;
    }
}


void semantic_analysis(program* p, symbol_table* functions, symbol_table* variables)
{
    semantic_analysis_functions(p->functions, functions, variables);
    semantic_analysis_stmts(p->program_block, functions, variables, NULL);
}
