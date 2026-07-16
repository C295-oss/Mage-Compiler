#ifndef ERROR_H
#define ERROR_H

#include <stdlib.h>
#include <stdio.h>

#include "ast.h"

#define RED_TEXT "\x1B[31m"
#define YELLOW_TEXT "\x1B[33m"
#define RESET_COLOR "\x1B[0m"


typedef enum WARNING_TYPE
{
    // TODO: Fill out with more warnings
    UNNESSESARY_PAREN,
    UNUSED_VAR,
    CAPITALIZE_CONSTANT,
    CAPITALIZE_STATIC,
    SNAKE_CASE,
    VAR_SHADOW,
    SWITCH_FALL
};

typedef enum ERROR_TYPE
{
    // TODO: Fill out with more errors
    SYNTAX_ERROR,
    TYPE_ERROR,
    INVALID_OPERATION,
    UNINIT_VAR,
    MISSING_RETURN,
    CONST_VIOLATION,
};

void warning(enum WARNING_TYPE warning_ty, int line, int col, stmt_node* code_snippet);

void error(enum ERROR_TYPE, int line, int col, stmt_node* code_snippet);

#endif
