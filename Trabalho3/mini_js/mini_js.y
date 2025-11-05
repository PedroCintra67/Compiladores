%{

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

map<string, int> symbolTable;
int linha = 1, coluna = 1; 

struct Atributos {
    vector<string> c;
    int linha = 0, coluna = 0;
    void clear() { c.clear(); }
};

#define YYSTYPE Atributos

extern "C" int yylex();
int yyparse();
void yyerror(const char *);
extern char* yytext;

void declare_var(string name, int line) {
    if (symbolTable.count(name)) {
        fprintf(stderr, "Erro: a variável '%s' ja foi declarada na linha %d.\n", name.c_str(), symbolTable[name]);
        exit(1);
    }
    symbolTable[name] = line;
}

void check_var_exists(string name) {
    if (!symbolTable.count(name)) {
        fprintf(stderr, "Erro: a variável '%s' não foi declarada.\n", name.c_str());
        exit(1);
    }
}

vector<string> concatena( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, string b );
vector<string> operator+( string a, vector<string> b );
vector<string> resolve_enderecos( vector<string> entrada );
string gera_label( string prefixo );
void print( vector<string> codigo );
string use_label( string definicao );

%}

%token ID IF ELSE LET PRINT FOR WHILE
%token CDOUBLE CSTRING CINT
%token AND OR ME_IG MA_IG DIF IGUAL
%token MAIS_IGUAL MAIS_MAIS
%token IFX

%nonassoc ELSE
%nonassoc IFX
%right '=' MAIS_IGUAL
%left  OR
%left  AND
%left  IGUAL DIF
%nonassoc '<' '>' ME_IG MA_IG
%left  '+' '-'
%left  '*' '/' '%'
%left  MAIS_MAIS
%right UMINUS
%left  '[' '.'

%%

S : CMDs { print( resolve_enderecos( $1.c + "." ) ); }
  ;

CMDs : CMDs CMD { $$.c = $1.c + $2.c; }
     | %empty
     | CMD
     ;

CMD : OPEN_CMD
    | CLOSED_CMD
    ;

OPEN_CMD : IF '(' E ')' CMD
         {
           string lbl_true_def = gera_label("if_true");
           string lbl_fim_def = gera_label("if_fim");
           $$.c = $3.c + use_label(lbl_true_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_true_def + $5.c + lbl_fim_def;
         }
         | IF '(' E ')' CLOSED_CMD ELSE OPEN_CMD
         {
           string lbl_true_def = gera_label("if_true");
           string lbl_fim_def = gera_label("if_fim");
           $$.c = $3.c + use_label(lbl_true_def) + "?" + $7.c + use_label(lbl_fim_def) + "#" + lbl_true_def + $5.c + lbl_fim_def;
         }
         ;

CLOSED_CMD : IF '(' E ')' CLOSED_CMD ELSE CLOSED_CMD
           {
             string lbl_true_def = gera_label("if_true");
             string lbl_fim_def = gera_label("if_fim");
             $$.c = $3.c + use_label(lbl_true_def) + "?" + $7.c + use_label(lbl_fim_def) + "#" + lbl_true_def + $5.c + lbl_fim_def;
           }
           | OTHER_CMDS
           ;

OTHER_CMDS : CMD_LET ';'
           | E ';'        { if(!$1.c.empty()) $$.c = $1.c + "^"; }
           | ';'          { $$.c.clear(); }
           | CMD_WHILE
           | CMD_FOR
           | '{' CMDs '}' { $$.c = $2.c; }
           ;

CMD_LET : LET var_list { $$ = $2; }
        ;

CMD_WHILE : WHILE '(' E ')' CMD
          {
            string lbl_cond_def = gera_label("while_cond");
            string lbl_body_def = gera_label("while_body");
            string lbl_fim_def = gera_label("while_fim");
            $$.c = lbl_cond_def + $3.c + use_label(lbl_body_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_body_def + $5.c + use_label(lbl_cond_def) + "#" + lbl_fim_def;
          }
          ;

CMD_FOR : FOR '(' for_init ';' E_optional ';' E_optional ')' CMD
        {
          string lbl_test_def = gera_label("for_test");
          string lbl_body_def = gera_label("for_body");
          string lbl_fim_def = gera_label("for_fim");
          
          $$.c = $3.c + use_label(lbl_test_def) + "#" + lbl_body_def + $9.c + $7.c + "^" + lbl_test_def + $5.c + use_label(lbl_body_def) + "?" + lbl_fim_def;
        }
        ;

for_init : LET var_list { $$ = $2; }
         | E_optional { $$.c = $1.c + "^"; }
         ;

E_optional : E | %empty { $$.c.clear(); };

var_list : var_decl ',' var_list { $$.c = $1.c + $3.c; }
         | var_decl
         ;

var_decl : ID
         {
           declare_var($1.c[0], $1.linha);
           $$.c = $1.c + "&";
         }
         | ID '=' E
         {
           declare_var($1.c[0], $1.linha);
           $$.c = $1.c + "&" + $1.c + $3.c + "=" + "^";
         }
         ;

LVALUE : ID
       {
         check_var_exists($1.c[0]);
         $$.c = $1.c;
       }
       ;

LVALUEPROP : E '[' E ']' { $$.c = $1.c + $3.c; }
           | E '.' ID   { $$.c = $1.c + $3.c; }
           ;

E : LVALUE '=' E           { $$.c = $1.c + $3.c + "="; }
  | LVALUEPROP '=' E       { $$.c = $1.c + $3.c + "[=]"; }
  | LVALUE MAIS_IGUAL E    { $$.c = $1.c + $1.c + "@" + $3.c + "+" + "="; }
  | LVALUEPROP MAIS_IGUAL E { $$.c = $1.c + $1.c + "[@]" + $3.c + "+" + "[=]"; }
  | LVALUE MAIS_MAIS       { $$.c = $1.c + "@" + $1.c + $1.c + "@" + "1" + "+" + "=" + "^"; }
  | E '+' E                { $$.c = $1.c + $3.c + "+"; }
  | E '-' E                { $$.c = $1.c + $3.c + "-"; }
  | E '*' E                { $$.c = $1.c + $3.c + "*"; }
  | E '/' E                { $$.c = $1.c + $3.c + "/"; }
  | E '<' E                { $$.c = $1.c + $3.c + "<"; }
  | E '>' E                { $$.c = $1.c + $3.c + ">"; }
  | E IGUAL E              { $$.c = $1.c + $3.c + "=="; }
  | E ME_IG E              { $$.c = $1.c + $3.c + "<="; }
  | E MA_IG E              { $$.c = $1.c + $3.c + ">="; }
  | E DIF E                { $$.c = $1.c + $3.c + "!="; }
  | CDOUBLE                { $$.c = $1.c; }
  | CINT                   { $$.c = $1.c; }
  | CSTRING                { $$.c = $1.c; }
  | LVALUE                 { $$.c = $1.c + "@"; }
  | LVALUEPROP             { $$.c = $1.c + "[@]"; }
  | '(' E ')'              { $$.c = $2.c; }
  | '{' '}'                { $$.c = vector<string>{"{}"}; }
  | '[' ']'                { $$.c = vector<string>{"[]"}; }
  | '-' E %prec UMINUS     { $$.c = vector<string>{"0"} + $2.c + "-"; }
  ;

%%

#include "lex.yy.c"

vector<string> concatena( vector<string> a, vector<string> b ) { a.insert( a.end(), b.begin(), b.end() ); return a; }
vector<string> operator+( vector<string> a, vector<string> b ) { return concatena( a, b ); }
vector<string> operator+( vector<string> a, string b ) { a.push_back( b ); return a; }
vector<string> operator+( string a, vector<string> b ) { return vector<string>{ a } + b; }

void print( vector<string> codigo ) {
    for( const auto& s : codigo )
        cout << s << " ";
    cout << endl;
}

string gera_label( string prefixo ) {
    static int n = 0;
    return prefixo + "_" + to_string( ++n ) + ":";
}

string use_label( string definicao ) {
    return definicao.substr(0, definicao.length() - 1);
}

vector<string> resolve_enderecos( vector<string> entrada ) {
    map<string, int> tabela_labels;
    vector<string> saida;

    for( const auto& token : entrada ) {
        if ( !token.empty() && token.back() == ':' ) {
            // Mapeia o nome do label (sem o ':') para o endereço atual
            tabela_labels[token.substr(0, token.length() - 1)] = saida.size();
        } else {
            saida.push_back(token); 
        }
    }

    for (auto& token : saida) {
        if (tabela_labels.count(token)) {
            token = to_string(tabela_labels[token]);
        }
    }
    return saida;
}

void yyerror( const char* st ) {
    fprintf(stderr, "Erro de sintaxe na linha %d, coluna %d perto de '%s'\n", linha, coluna, yytext);
    exit(1);
}

int main( int argc, char* argv[] ) {
    yyparse();
    return 0;
}