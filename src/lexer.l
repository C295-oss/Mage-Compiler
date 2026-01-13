%{
	#include "ast.h"
    #include <string.h>
	#include <assert.h>
	#include "parser.tab.h"

    int col = 1;
	int row = 1;

	void err()
	{
		fprintf(stderr, "Lexer Error: Illegal token at line %d, col %d", row, col);
		exit(1);
	}

	static char buf[100000];
	static int size = 0;

	static void add_buf(char c) {
		assert(size < sizeof(buf));
		buf[size++] = c;
	}
%}

%option noyywrap

%x STR
%x PROGRAM

%%

<INITIAL>.          { yyless(0); BEGIN(PROGRAM); }

<PROGRAM>{
	"#".*                   { row += 1; }

	"\n"                    { col = 0; row += 1; }
	"\t"                    { col += yyleng; }
	" "               		{ col += yyleng; }


	"var"                   { return VAR; }
	"static"                { return STATIC; }

	"let"					{ return LET; }
	"return"                { return RETURN; }
	"if"                    { return IF; }
	"else"                  { return ELSE; }
	"while"                 { return WHILE; }
	"do"                    { return DO; }
	"for"                   { return FOR; }
	"function"              { return FUNCTION; }
	"print"					{ return PRINT; }
	
	"int"                   { return TY_INT; }
	"string"                { return TY_STR; }
	"void"                  { return TY_VOID; }
	"double"                { return TY_DOUBLE; }

	"&&"                    { return AND; }
	"||"                    { return OR; }

	"=="                    { return EQUAL; 	}
	">="					{ return GE; 		}
	">"						{ return GT; 		}
	"<="					{ return LE; 		}
	"<"						{ return LT; 		}
	"!="                    { return NOT_EQUAL; }
	"+="                    { return ADD_EQUAL; }
	"-="                    { return SUB_EQUAL; }
	"*="                    { return MUL_EQUAL; }
	"/="                    { return DIV_EQUAL; }
	"%%="                   { return MOD_EQUAL; }
	"^="                    { return XOR_EQUAL; }

	\"                  	{ size = 0; BEGIN(STR); }

	[0-9]+\.[0-9]* { yylval.dconst = atof(yytext); return DOUBLE; }
	[0-9]+                  { yylval.iconst = atoi(yytext); return INT; }
	[a-zA-Z][a-zA-Z0-9]* { yylval.strconst = strdup(yytext); return NAME; }


	"{"                     { return L_CURL_BRAC; }
	"}"                     { return R_CURL_BRAC; }
	"["                     { return L_BRAC; }
	"]"                     { return R_BRAC; }
	"("                     { return L_PAREN; }
	")"                     { return R_PAREN; }	

	"~"                     { return TILDE; }
	"!"                     { return NOT; }
	";"						{ return SEMICOLON; }
	"."                     { return PERIOD; }
	","						{ return COMMA; }
	"+"                     { return ADD; }
	"-"                     { return SUB; }
	"*"                     { return MUL; }
	"/"                     { return DIV; }
	"%%"                    { return HASH; }
	"^"                     { return XOR; }
	"="                     { return ASSIGN; }
	"->"					{ return ARROW; }

    [0-9]+[a-zA-Z]          { err(); }
	.                       { err(); }
}

<STR>{
    \"                	{ add_buf('\0'); yylval.strconst = strdup(buf); BEGIN(PROGRAM); return STRING; }
    .                   { add_buf(yytext[0]); }
    "\\n"               { add_buf('\n'); }
    "\\t"               { add_buf('\t'); }

}
