%{
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream> 

using namespace std;


int emit_token( int code );


extern YYSTYPE yylval; 
extern int line_num, col_num; 

string lex_buffer; 

vector<string> tokenize_str(const string& input) {
    vector<string> tokens;
    stringstream ss(input);
    string temp;

    while (ss >> temp) {
        tokens.push_back(temp);
    }
    return tokens;
}

string trim_asm_block(char* text) {
    string str_val = text;
    return str_val.substr(4, str_val.length() - 5);
}

%}

DIGIT       [0-9]
LETTER      [A-Za-z_]
INTEGER     {DIGIT}+
LIT_DOUBLE  {DIGIT}+"."{DIGIT}+([Ee][+\-]?{DIGIT}+)?
UNDERSCORE  "_"
IDENTIFIER  ({LETTER}|{UNDERSCORE}|\$)({LETTER}|{DIGIT}|{UNDERSCORE})*
LIT_STR     \"([^"\\]|\\.|\"\")*\"|\'([^'\\]|''|\\.|\'\')*\'

%%

"\t"        { col_num += 4; }
" "         { col_num++; }
"\n"        { line_num++; col_num = 1; }

{LIT_DOUBLE} { return emit_token( NUM_DOUBLE ); }
{INTEGER}    { return emit_token( NUM_INT ); } 

"&&"        { return emit_token( OP_AND ); }
"||"        { return emit_token( OP_OR ); }
"<="        { return emit_token( LE_OP ); }
">="        { return emit_token( GE_OP ); }
"!="        { return emit_token( NE_OP ); }
"=="        { return emit_token( EQ_OP ); }

"+="        { return emit_token( ADD_ASSIGN ); }
"++"        { return emit_token( INC_OP ); }
"--"        { return emit_token( DEC_OP ); }
"=>"        { return emit_token( ARROW_OP ); }

"let"       { return emit_token( KW_LET ); }
"const"     { return emit_token( KW_CONST ); }  
"var"       { return emit_token( KW_VAR ); }    
"if"        { return emit_token( KW_IF ); }
"else"      { return emit_token( KW_ELSE ); }
"for"       { return emit_token( KW_FOR ); }
"while"     { return emit_token( KW_WHILE ); }

"true"      { return emit_token( KW_TRUE ); }  
"false"     { return emit_token( KW_FALSE ); }

"function"  { return emit_token( KW_FUNCTION ); } 
"return"    { return emit_token( KW_RETURN ); }   

"asm{"[^}\n]*"}" { 
                lex_buffer = trim_asm_block( yytext ); 
                yylval.code = tokenize_str( lex_buffer ); 
                col_num += strlen( yytext ); 
                yylval.line_num = line_num;
                yylval.col_num = col_num;
                return ASM_BLOCK; 
               }

{IDENTIFIER} { return emit_token( ID_TOKEN ); }

{LIT_STR}    { return emit_token ( STR_LITERAL );}

"{"         { return emit_token( *yytext ); }
"}"         { return emit_token( *yytext ); }

.           { return emit_token( *yytext ); }

%%
 
int emit_token( int code ) {  
  yylval.code = vector<string>{ yytext };
  col_num += strlen( yytext ); 
  
  yylval.line_num = line_num;
  yylval.col_num = col_num;
  yylval.num_args = 0; 

  return code;
}

int yywrap() {
    return 1;
}