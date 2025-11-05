%option 8bit

%{
int token( int tk );
extern YYSTYPE yylval;
extern int linha, coluna;
%}

D           [0-9]
L           [a-zA-Z_]
INT         {D}+
DOUBLE      {D}+"."{D}+([Ee][+\-]?{D}+)?
ID          ({L}|\$)({L}|{D})*
STRING      ["“]([^"”\\]|\\.)*["”]|['‘]([^'’\\]|\\.)*['’]

%%

[ \t\r]+    { coluna += yyleng; }
\n          { linha++; coluna = 1; }

{DOUBLE}    { return token( CDOUBLE ); }
{INT}       { return token( CINT ); } 

"<="        { return token( ME_IG ); }
">="        { return token( MA_IG ); }
"!="        { return token( DIF ); }
"=="        { return token( IGUAL ); }
"+="        { return token( MAIS_IGUAL ); }
"++"        { return token( MAIS_MAIS ); }
"--"       { return token( MENOS_MENOS ); }
"<"         { return token('<'); }
">"         { return token('>'); }

"let"       { return token( LET ); }
"if"        { return token( IF ); }
"else"      { return token( ELSE ); }

"for"       { return token( FOR ); }
"while"     { return token( WHILE ); }
"function"  { return token( FUNCTION ); }
"return"    { return token( RETURN ); }
"const"     { return token( CONST ); }  
"var"       { return token( VAR ); }
"true"    { return TRUE; }
"false"   { return FALSE; }

"asm{"[^}\n]*"}"  {
                      string interior = trim( yytext + 3, " \t\n\r\f\v{}" );
                      yylval.c = tokeniza( interior );
                      coluna += strlen( yytext );
                      return ASM;
                    }


"{"         { return token('{'); }
"}"         { return token('}'); }
"["         { return token('['); }
"]"         { return token(']'); }

{ID}        { return token( ID ); }
{STRING}    { return token ( CSTRING );}

.           { return token( *yytext ); }

%%

int token( int tk ) {  
  yylval.c = vector<string>{ yytext };
  yylval.linha = linha;
  yylval.coluna = coluna;
  return tk;
}