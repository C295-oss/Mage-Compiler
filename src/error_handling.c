#include "error_handling.h"


// TODO: figure out how to get the code snippet to display where the warning/error is
// TODO: add row, column to ast.h structs to get code snippet from source file 


void print_warning(enum WARNING_TYPE warning_ty, stmt_node* code_snippet)
{
    switch (warning_ty)
    {
        case UNNESSESARY_PAREN:
            {
                fprintf(stdout, "Remove unnessesary parenthesis\n");
                break;
            }
        case UNUSED_VAR:
            {
                fprintf(stdout, "");
                break;
            }
        case CAPITALIZE_CONSTANT:
            {
                fprintf(stdout, "");
                break;
            }
        case CAPITALIZE_STATIC:
            {
                fprintf(stdout, "");
                break;
            }
        case SNAKE_CASE:
            {
                fprintf(stdout, "");
                break;
            }
        default:
            fprintf(stderr, "%s[ERROR]%s Dev forgot to implement something...\n", RED_TEXT, RESET_COLOR);
    };
}


void warning(enum WARNING_TYPE warning_ty, int line, int col, stmt_node* code_snippet)
{
    fprintf(stdout, "%s[WARNING]%s\n", YELLOW_TEXT, RESET_COLOR);
    print_warning(warning_ty, NULL);
}


void print_error(enum ERROR_TYPE error_ty, stmt_node* code_snippet)
{
    switch (error_ty)
    {
        case SYNTAX_ERROR:
            {
                fprintf(stdout, "");
                break;
            }
        case TYPE_ERROR:
            {
                fprintf(stdout, "");
                break;
            }
        case INVALID_OPERATION:
            {
                fprintf(stdout, "");
                break;
            }
        default:
            fprintf(stderr, "%s[ERROR]%s Dev forgot to implement something...\n", RED_TEXT, RESET_COLOR);
    };
}


void error(enum ERROR_TYPE, int line, int col, stmt_node* code_snippet)
{
    fprintf(stderr, "%s[ERROR]%s\n", RED_TEXT, RESET_COLOR);
}
