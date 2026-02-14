#include <cstddef>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "ir.hpp"


extern "C" 
{
    #include "ast.h"
    #include "semantic_analysis.h"
    #include "semantic_type_checking.h"
    #include "error_handling.h"
    #include "symbol.h"

    int yyparse();
    int yylex();

    extern FILE* yyin;
    symbol_table* functions = NULL;
    symbol_table* variables = NULL;
}

program p;
FILE* src_code;

int main(int argc, char** argv)
{
    char* file_name;
    char* out_name;

    functions = (symbol_table*)calloc(1, sizeof(symbol_table));
    variables = (symbol_table*)calloc(1, sizeof(symbol_table));


    // Handle user input
    switch (argc)
    {
        case 3:
            file_name = argv[1];
            out_name = argv[2];
            break;
        case 2:
            file_name = argv[1];
            break;
        default:
            fprintf(stderr, "User input invalid");
            assert(0); 
    }

    p.program_block = NULL;
    p.functions = NULL;

    src_code = fopen(file_name, "r");
    if (!src_code)
    {
        fprintf(stderr, "cannot open %s\n", file_name);
        return 1;
    }
    yyin = src_code;

    // Lexing/Parsing
    printf("Lexing/Parsing\n");
    yyparse(); 

    // Semantic Analysis/Type Checking
    printf("Semantic Analysis/Type Checking\n");
    
    printf("semantic analysis\n");
    semantic_analysis(&p, &functions, &variables);
    
    printf("type checking\n");
    semantic_type_check(&p, &functions, &variables);

    // AST to IR Tree -> IR
    printf("AST to IR Tree -> IR\n");
    if (out_name)
    {
        printf("ast_to_ir(&p, out_name);\n");
        ast_to_ir(&p, out_name);
    }
    else
    {
        ast_to_ir(&p, "a");
    }

    return 0;
}
