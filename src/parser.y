%{
    #include "ast.h"
    #include <stdio.h>
    #include <stdlib.h>
    #include <assert.h>
    #include <printf.h>
    #include <string.h>

    extern program p;

    int yylex(void);

    void yyerror(const char* s)
    {
        fprintf(stderr, "Parsing Error %s\n", s);
        exit(1);
    }
%}

%union vars
{
    char* strconst;
    int iconst;
    double dconst;
    char* name;

    list* stmts;
    stmt_node* stmt;

    list* funcs;
    fuction_node* func;

    list* fargs;
    list* farg;
    list* args;
    list* arg;

    type_node* type;
    expr_node* expr;
}


%define parse.error verbose


%token ASSIGN;
%token RETURN;
%token IF;
%token ELSE;
%token WHILE;
%token DO;
%token FOR;
%token FUNCTION;
%token PRINT;

%token LET;
%token CONST;
%token STATIC;
%token VAR;

%token TY_INT;
%token TY_DOUBLE;
%token TY_STR;
%token TY_VOID;

%token ADD;
%token SUB;
%token MUL;
%token DIV;
%token MOD;
%token XOR;

%token L_BRAC;
%token R_BRAC;
%token L_PAREN;
%token R_PAREN;
%token L_CURL_BRAC;
%token R_CURL_BRAC;

%token HASH;
%token NOT;
%token TILDE;
%token PERIOD;
%token COLON;
%token SEMICOLON;
%token COMMA;
%token ARROW;

%token EQUAL;
%token NOT_EQUAL;
%token AND;
%token OR;
%token GT;
%token GE;
%token LT;
%token LE;


%token <name>       NAME;
%token <iconst>     INT;
%token <strconst>   STRING;
%token <dconst>     DOUBLE;

%type <stmts>       program stmts
%type <stmt>        stmt
%type <expr>        expr
%type <type>        type
%type <funcs>       funcs
%type <func>       func
%type <fargs>       func_args
%type <farg>        func_arg
%type <args>        args
%type <arg>         arg

%left ASSIGN
%left OR
%left AND
%left XOR
%left MUL DIV MOD
%left EQUAL NOT_EQUAL
%left GT GE LT LE
%left ADD SUB
%left NOT
%left L_PAREN R_PAREN L_BRAC R_BRAC


%start program

%%

program: funcs stmts                                                                    { p.functions = $1; p.program_block = $2;       }
    ;

funcs:
    /* empty */                                                                         { $$ = NULL;                                    }
    | funcs func                                                                        { $$ = ListAppend($1, $2);                      }
    ;

func:
    FUNCTION NAME L_PAREN func_args R_PAREN ARROW type L_CURL_BRAC stmts R_CURL_BRAC    { $$ = FunctionDecNode($2, $4, $9, $7);         }
    ;

func_arg:
    NAME COLON type                                                                     { $$ = ListPrepend(Param($1, $3), NULL);                   }
    | NAME COLON type COMMA func_arg                                                    { $$ = ListPrepend(Param($1, $3), $5);          }
    ;

func_args:
    /* empty */                                                                         { $$ = NULL;                                    }                               
    | func_arg                                                                          { $$ = $1;                                      }
    ;

stmts:
    /* empty */                                                                         { $$ = NULL; }
    | stmt stmts                                                                        { $$ = ListPrepend($1, $2); }
    ;

stmt:
    RETURN expr SEMICOLON                                                               { $$ = RetStmtNode($2);                         }
    | PRINT L_PAREN expr R_PAREN SEMICOLON                                              { $$ = PrintStmtNode($3); } 
    | IF expr L_CURL_BRAC stmts R_CURL_BRAC                                             { $$ = IfStmtNode($2, $4);                      }
    | WHILE expr L_CURL_BRAC stmts R_CURL_BRAC                                          { $$ = WhileStmtNode($2, $4);                   }
    | DO L_CURL_BRAC stmts R_CURL_BRAC WHILE expr SEMICOLON                             { $$ = DoWhileStmtNode($3, $6);                 }
    | FOR expr L_CURL_BRAC stmts R_CURL_BRAC                                            { $$ = LoopStmtNode($2, $4);                    }
    | NAME ASSIGN expr SEMICOLON                                                         { $$ = AssignStmtNode($1, $3);                  }
    | NAME L_PAREN args R_PAREN SEMICOLON                                               { $$ = FunCallStmtNode($1, $3);                 }

    | LET NAME COLON type ASSIGN expr SEMICOLON                                          { $$ = LocVarDeclStmtNode($2, $4, $6, 0, 0);    }
    | CONST NAME COLON type ASSIGN expr SEMICOLON                                        { $$ = LocVarDeclStmtNode($2, $4, $6, 0, 1);    }
    | STATIC NAME COLON type ASSIGN expr SEMICOLON                                       { $$ = LocVarDeclStmtNode($2, $4, $6, 1, 0);    }

    | NAME ADD ASSIGN expr SEMICOLON                                                     { $$ = AssignStmtNode($1, BinaryOpNode(NameNode($1), add_op, $4)); }                                                     
    | NAME SUB ASSIGN expr SEMICOLON                                                     { $$ = AssignStmtNode($1, BinaryOpNode(NameNode($1), sub_op, $4)); }
    | NAME MUL ASSIGN expr SEMICOLON                                                     { $$ = AssignStmtNode($1, BinaryOpNode(NameNode($1), mul_op, $4)); }
    | NAME DIV ASSIGN expr SEMICOLON                                                     { $$ = AssignStmtNode($1, BinaryOpNode(NameNode($1), div_op, $4)); }
    
    ;

type:
    TY_VOID                                                                             { $$ = VoidTypeNode();                          }
    | TY_INT                                                                            { $$ = IntTypeNode();                           }
    | TY_STR                                                                            { $$ = StrTypeNode();                           }
    | TY_DOUBLE                                                                         { $$ = DoubleTypeNode();                        }
    ;

expr:
    INT                                                                                 { $$ = IntNode($1);                             }
    | DOUBLE                                                                            { $$ = DoubleNode($1);                          }
    | STRING                                                                            { $$ = StringNode($1);                          }
    | NAME                                                                              { $$ = NameNode($1);                            }
    
    | expr GT expr                                                                      { $$ = BinaryOpNode($1,gt_op,$3);               }
    | expr GE expr                                                                      { $$ = BinaryOpNode($1,ge_op,$3);               }
    | expr LT expr                                                                      { $$ = BinaryOpNode($1,lt_op,$3);               }
    | expr LE expr                                                                      { $$ = BinaryOpNode($1,le_op,$3);               }
    | expr EQUAL expr                                                                   { $$ = BinaryOpNode($1,eq_op,$3);               }
    | expr NOT_EQUAL expr                                                               { $$ = BinaryOpNode($1,ne_op,$3);               }

    | expr AND expr                                                                     { $$ = BinaryOpNode($1,and_op,$3);              }
    | expr OR expr                                                                      { $$ = BinaryOpNode($1,or_op,$3);               }

    | expr XOR expr                                                                     { $$ = BinaryOpNode($1,xor_op,$3);              }
    | expr MOD expr                                                                     { $$ = BinaryOpNode($1,mod_op,$3);              }
    | expr DIV expr                                                                     { $$ = BinaryOpNode($1,div_op,$3);              }
    | expr MUL expr                                                                     { $$ = BinaryOpNode($1,mul_op,$3);              }
    | expr SUB expr                                                                     { $$ = BinaryOpNode($1,sub_op,$3);              }
    | expr ADD expr                                                                     { $$ = BinaryOpNode($1,add_op,$3);              }

    | L_PAREN expr R_PAREN                                                              { $$ = $2;                                      } 

    | NAME L_PAREN args R_PAREN                                                         { $$ = FunCallNode($1, $3);                     }

    | NOT expr                                                                          { $$ = UnaryOpNode(not_op, $2);                 }

    ;

args:
    /* empty */                                                                         { $$ = NULL;                                    }                           
    | arg                                                                               { $$ = $1;                                      }
    ;

arg:
    expr                                                                                { $$ = ListPrepend($1, NULL);                   }
    | expr COMMA arg                                                                    { $$ = ListPrepend($1, $3);                     }
    ;
