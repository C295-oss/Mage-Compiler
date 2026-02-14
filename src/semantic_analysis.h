#ifndef SEMANTIC_ANALYSIS_SYM_H
#define SEMANTIC_ANALYSIS_SYM_H
// Header guards prevent double inclusions

#include <assert.h>
#include <stdio.h>

#include "ast.h"
#include "symbol.h"

void semantic_analysis(program* p, symbol_table** functions, symbol_table** variables);

#endif