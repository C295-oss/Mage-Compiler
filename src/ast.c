#include "ast.h"
#include <assert.h>
#include <stdlib.h>


static type_node int_type_node = { int_type };
static type_node str_type_node = { str_type };
static type_node void_type_node = {void_type };
static type_node double_type_node = { double_type };
static type_node name_type_node = { name_type };


list* ListPrepend(void* head, list* tail)
{
    list* l = malloc(sizeof(list));
    l->value = head;
    l->next = tail;

    return l;
}


list* ListAppend(void* head, list* tail)
{
    list* l = malloc(sizeof(list));
    l->value = head;
    l->next = NULL;

    if (tail == NULL)
        return l;
    
    list* temp = l;
    while(temp->next)
        temp = temp->next;
    
    temp->next = l;
    return temp;
}


type_node* IntTypeNode(void)
{
    return &int_type_node;
}


type_node* StrTypeNode(void)
{
    return &str_type_node;
}


type_node* VoidTypeNode(void)
{
    return &void_type_node;
}


type_node* DoubleTypeNode(void)
{
    return &double_type_node;
}


type_node* NameTypeNode(void)
{
    return &name_type_node;
}


char* TypeToString(type_node* type)
{
    switch (type->kind)
    {
        case int_type:
            return "int";
        case str_type:
            return "string";
        case void_type:
            return "void";
        case double_type:
            return "double";
        case name_type:
            return "name";
        default:
            assert(0);
    }
}

expr_node* IntNode(int val)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = int_expr;
    node->data.int_val = val;
    return node;
}


expr_node* StringNode(char* val)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = str_expr;
    node->data.string_val = val;
    return node;
}


expr_node* DoubleNode(double val)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = double_type;
    node->data.double_val = val;
    return node;
}

expr_node* NameNode(char* val)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = name_type;
    node->data.string_val = val;
    return node;
}

expr_node* UnaryOpNode(unop op, expr_node* val)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = unop_expr;
    node->data.un_ops.op = op;
    node->data.un_ops.val = val;
    return node;
}


expr_node* BinaryOpNode(expr_node* lhs, binop op, expr_node* rhs)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = binop_expr;
    node->data.bin_ops.lhs = lhs;
    node->data.bin_ops.op = op;
    node->data.bin_ops.rhs = rhs;
    return node;
}


expr_node* FunCallNode(char* name, list* args)
{
    expr_node* node = malloc(sizeof(expr_node));
    node->kind = function_call_expr;
    node->data.function_call.name = name;
    node->data.function_call.args = args;
    return node;
}


stmt_node* RetStmtNode(expr_node* expr)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = return_stmt;
    node->data.return_stmt = expr;
    return node;
}


stmt_node* PrintStmtNode(expr_node* expr)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = print_stmt;
    node->data.print_expr_stmt = expr;
    return node;
}


stmt_node* IfStmtNode(expr_node* cond, list* block)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = if_stmt;
    node->data.if_stmt.cond = cond;
    node->data.if_stmt.block = block;
    return node;
}


stmt_node* WhileStmtNode(expr_node* cond, list* block)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = while_stmt;
    node->data.while_stmt.cond = cond;
    node->data.while_stmt.block = block;
    return node;
}


stmt_node* DoWhileStmtNode(list* block, expr_node* cond)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = while_stmt;
    node->data.while_stmt.cond = cond;
    node->data.while_stmt.block = block;
    return node;
}


stmt_node* LoopStmtNode(expr_node* cond, list* block)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = while_stmt;
    node->data.while_stmt.cond = cond;
    node->data.while_stmt.block = block;
    return node;
}


stmt_node* AssignStmtNode(char* name, expr_node* val)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = assign_stmt;
    node->data.assign_stmt.name = name;
    node->data.assign_stmt.val = val;
    return node;
}


stmt_node* FunCallStmtNode(char* name, list* args)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = fun_call_stmt;
    node->data.fun_call_stmt.name = name;
    node->data.fun_call_stmt.args = args;
    return node;
}


stmt_node* LocVarDeclStmtNode(char* name, type_node* type, expr_node* val, int is_static, int is_const)
{
    stmt_node* node = malloc(sizeof(stmt_node));
    node->kind = loc_var_declare_stmt;
    node->data.loc_var_declare_stmt.name = name;
    node->data.loc_var_declare_stmt.type = type;
    node->data.loc_var_declare_stmt.val = val;
    node->data.loc_var_declare_stmt.is_static = is_static;
    node->data.loc_var_declare_stmt.is_const = is_const;
    return node;
}

param* Param(char* name, type_node* type)
{
    param* node = malloc(sizeof(param));
    node->name = name;
    node->type = type;
    return node;
}


fuction_node* FunctionDecNode(char* name, list* args, list* local_stmts, type_node* return_type)
{
    fuction_node* node = malloc(sizeof(fuction_node));
    node->args = args;
    node->local_stmts = local_stmts;
    node->name = name;
    node->return_type = return_type;
    return node;
}
