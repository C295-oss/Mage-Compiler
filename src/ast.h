#ifndef AST_H
#define AST_H

typedef struct list_ list;

struct list_ 
{
	void* value;
	struct list_* next;
};

list* ListPrepend(void* head, list* tail);
list* ListAppend(void* head, list* tail);

typedef struct program_
{
	list* functions;
	list* program_block;
} program;

// Expressions:


typedef struct type_node
{
	enum
	{
		int_type,
		str_type,
		void_type,
		double_type,
		name_type,
	} kind;
} type_node;

type_node* IntTypeNode(void);
type_node* StrTypeNode(void);
type_node* VoidTypeNode(void);
type_node* DoubleTypeNode(void);
type_node* NameTypeNode(void);

char* TypeToString(type_node* type);

// TODO: ADD MORE UNARY AND BINARY OPERATIONS

typedef enum
{
	not_op,
	neg_op,
} unop;

typedef enum
{
	add_op,
	sub_op,
	mul_op,
	div_op,
	mod_op,
	xor_op,

	eq_op,
	ne_op,
	gt_op,
	ge_op,
	lt_op,
	le_op,

	or_op,
	and_op
	
} binop;

typedef struct expr_node
{
	enum 
	{
		int_expr,
		double_expr,
		unop_expr,
		binop_expr,
		str_expr,
		name_expr,
		void_expr,
		function_call_expr,
	} kind;

	union
	{
		int int_val;
		char* string_val;
		double double_val;
		struct { unop op; struct expr_node* val; } un_ops;
		struct { struct expr_node* lhs; binop op; struct expr_node* rhs; } bin_ops;
		struct { char* name; list* args; } function_call;
	} data;

} expr_node;

expr_node* IntNode(int val);
expr_node* StringNode(char* val);
expr_node* DoubleNode(double val);
expr_node* NameNode(char* val);
expr_node* UnaryOpNode(unop op, expr_node* val);
expr_node* BinaryOpNode(expr_node* lhs, binop op, expr_node* rhs);
expr_node* FunCallNode(char* name, list* args);

// Statements


typedef struct stmt_node
{
	enum 
	{
		return_stmt,
		if_stmt,
		while_stmt,
		do_while_stmt,
		loop_stmt,
		loc_var_declare_stmt,
		assign_stmt,
		fun_call_stmt,
		print_stmt,
	} kind;

	union
	{
		expr_node* return_stmt;
		expr_node* print_expr_stmt;
		struct { expr_node* cond; list* block; 	} if_stmt;
		struct { expr_node* cond; list* block; 	} while_stmt;
		struct { list* block; expr_node* cond; 	} do_while_stmt;
		struct { expr_node* cond; list* block; 	} loop_stmt;
		struct { char* name; expr_node* val; 	} assign_stmt;
		struct { char* name; list* args; 		} fun_call_stmt;
	
		struct { 
			char* name;

			type_node* type; 
			expr_node* val; 
			
			int is_static; 
			int is_const; 
		} loc_var_declare_stmt;
		
	} data;
	
} stmt_node;


stmt_node* PrintStmtNode(expr_node* expr);
stmt_node* RetStmtNode(expr_node* expr);
stmt_node* IfStmtNode(expr_node* cond, list* block);
stmt_node* WhileStmtNode(expr_node* cond, list* block);
stmt_node* DoWhileStmtNode(list* block, expr_node* cond);
stmt_node* LoopStmtNode(expr_node* cond, list* block);
stmt_node* AssignStmtNode(char* name, expr_node* val);
stmt_node* FunCallStmtNode(char* name, list* args);
stmt_node* LocVarDeclStmtNode(char* name, type_node* type, expr_node* val, int is_static, int is_const);


// Functions

typedef struct param 
{
	type_node* type;
	char* name;
} param;

param* Param(char* name, type_node* type); 

typedef struct fuction_node
{
	char* name;
	list* args;
	list* local_stmts;
	type_node* return_type;
} fuction_node;

fuction_node* FunctionDecNode(char* name, list* args, list* local_stmts, type_node* return_type);

#endif
