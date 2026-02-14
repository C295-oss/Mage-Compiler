#include "ast.h"
#include "symbol.h"

#include <stdio.h>
#include <string.h>
#include <assert.h>

void semantic_type_check(program* p, symbol_table** functions, symbol_table** variables);
