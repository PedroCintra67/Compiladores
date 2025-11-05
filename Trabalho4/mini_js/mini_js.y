%{

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iterator>
#include <algorithm> 

using namespace std;

vector<map<string, int>> symbolTableStack = { {} }; 
string current_decl_kind; 
vector<string> funcoes_code; 
int linha = 1, coluna = 1; 

string gera_temp( string nome ) {
static int t = 0;
return string("temp_") + nome + to_string(++t);
}

void initializeSymbolTable() {
    symbolTableStack.push_back({});
}

struct Atributos {
vector<string> c;
vector<string> params;
int linha = 0;
int coluna = 0;
vector<string> esq;
vector<string> dir;
void clear() { 
c.clear(); 
params.clear(); 
esq.clear(); 
dir.clear(); 
linha = 0;
coluna = 0;
}
};

#define YYSTYPE Atributos

extern "C" int yylex();
int yyparse();
void yyerror(const char *);
extern char* yytext;

void declare_var(string name, int line) {
    map<string, int>& currentScope = symbolTableStack.back();
    if (currentScope.count(name)) {
        if (current_decl_kind != "var") {
           fprintf(stderr, "Erro: a variável '%s' já foi declarada na linha %d.\n", name.c_str(), currentScope[name]);
           exit(1);
        }
        currentScope[name] = line;
        return;
    }
    currentScope[name] = line;
}

void check_var_exists(string name) {
    if (symbolTableStack.empty()) {
        fprintf(stderr, "Erro interno: Pilha de escopos vazia!\n");
        exit(1);
    }
    for (int i = symbolTableStack.size() - 1; i >= 0; --i) {
        if (symbolTableStack[i].count(name)) {
            return;
        }
    }
    fprintf(stderr, "Erro: a variável '%s' não foi declarada.\n", name.c_str());
    exit(1);
}

vector<string> concatena( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, vector<string> b );
vector<string> operator+( vector<string> a, string b );
vector<string> operator+( string a, vector<string> b );
vector<string> resolve_enderecos( vector<string> entrada );
string gera_label( string prefixo );
void print( vector<string> codigo );
string use_label( string definicao );
vector<int> alinhamento_return;

string trim( string s, const char* t = " \t\n\r\f\v" ) {
  s.erase(0, s.find_first_not_of(t));
  s.erase(s.find_last_not_of(t) + 1);
  return s;
}

vector<string> tokeniza(const string& s) {
    vector<string> tokens;
    stringstream ss(s);
    string token;
    bool ignora_undefined = false; 

    while (ss >> token) {
        if (ignora_undefined && token == "undefined") {
            ignora_undefined = false; 
            continue; 
        }
        if (token == "#") {
            ignora_undefined = true;
        } else {
            ignora_undefined = false; 
        }
        tokens.push_back(token);
    }
    return tokens;
}

%}

%token ID IF ELSE LET PRINT FOR WHILE
%token CDOUBLE CSTRING CINT
%token AND OR ME_IG MA_IG DIF IGUAL
%token MAIS_IGUAL MAIS_MAIS
%token IFX
%token FUNCTION RETURN CONST VAR
%token ASM
%token TRUE FALSE 
%token MENOS_MENOS 
%token PRE_INC PRE_DEC 
%right '=' MAIS_IGUAL
%left  OR
%left  AND
%left  IGUAL DIF
%nonassoc '<' '>' ME_IG MA_IG
%left  '+' '-'
%left  '*' '/' '%'
%right PRE_INC PRE_DEC UMINUS
%left MAIS_MAIS MENOS_MENOS
%left  '[' '.' '('
%left ASM

%nonassoc IFX
%nonassoc ELSE

%%

S : CMDs { 
        vector<string> final_code = $1.c + "." + funcoes_code;
        print( resolve_enderecos( final_code ) ); 
    }
  ;

CMDs : CMDs CMD { $$.c = $1.c + $2.c; }
     | %empty
     | CMD
     ;

CMD : IF '(' E ')' CMD %prec IFX
    {
        string lbl_true_def = gera_label("if_true");
        string lbl_fim_def = gera_label("if_fim");
        $$.c = $3.c + use_label(lbl_true_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_true_def + $5.c + lbl_fim_def;
    }
    | IF '(' E ')' CMD ELSE CMD
    {
        string lbl_true_def = gera_label("if_true");
        string lbl_fim_def = gera_label("if_fim");
        $$.c = $3.c + use_label(lbl_true_def) + "?" + $7.c + use_label(lbl_fim_def) + "#" + lbl_true_def + $5.c + lbl_fim_def;
    }
    | WHILE '(' E ')' CMD
    {
        string lbl_cond_def = gera_label("while_cond");
        string lbl_body_def = gera_label("while_body");
        string lbl_fim_def = gera_label("while_fim");
        $$.c = lbl_cond_def + $3.c + use_label(lbl_body_def) + "?" + use_label(lbl_fim_def) + "#" + lbl_body_def + $5.c + use_label(lbl_cond_def) + "#" + lbl_fim_def;
    }
    | FOR '(' for_init ';' E_optional ';' E_optional ')' CMD
    {
        string lbl_test_def = gera_label("for_test");
        string lbl_body_def = gera_label("for_body");
        string lbl_fim_def = gera_label("for_fim");
        $$.c = $3.c + use_label(lbl_test_def) + "#" + lbl_body_def + $9.c + $7.c + "^" + lbl_test_def + $5.c + use_label(lbl_body_def) + "?" + lbl_fim_def;
    }
    | declaration_statement    { $$ = $1; }
    | expression_statement     { $$ = $1; }
    | ';'                    { $$.c.clear(); }
    | '{' 
    {
        symbolTableStack.push_back({});
        if (!alinhamento_return.empty()) alinhamento_return.back()++;
    }
    CMDs 
    '}' {
        symbolTableStack.pop_back(); 
        if (!alinhamento_return.empty()) alinhamento_return.back()--;
        $$.c = "<{" + $3.c + "}>"; 
    }
    
    | E ASM ';' { $$.c = $1.c + $2.c; } 
    
    | RETURN E ';'
    {
        if (alinhamento_return.empty()) {  
            cerr << "Erro: 'return' fora de função." << endl; 
            exit(1); 
        }
        vector<string> pops;
        for (int i = 0; i < alinhamento_return.back(); ++i) pops = pops + "}>";  
        $$.c = $2.c + "'&retorno'" + "@" + pops + "~"; 
    }
    | RETURN ';'
    {
        if (alinhamento_return.empty()) {  
            cerr << "Erro: 'return' fora de função." << endl; 
            exit(1); 
    }
        vector<string> pops;
        for (int i = 0; i < alinhamento_return.back(); ++i) pops = pops + "}>";  
        $$.c = vector<string>{"undefined"} + "@" + "'&retorno'" + "@" + pops + "~";  
    }
    
    | FUNCTION ID 
      '(' param_list ')' 
      { 
          current_decl_kind = "var"; 
          declare_var($2.c[0], $2.linha); 
          string func_body_label_def = gera_label($2.c[0] + $2.c[0]);           
          symbolTableStack.push_back({}); 
          alinhamento_return.push_back(0);
          $$.c.clear();
          $$.c.push_back(func_body_label_def); 
          $$.c.insert($$.c.end(), $4.c.begin(), $4.c.end());          
          $$.params = $4.params; 
          for (const string& param_name : $4.params) {
              declare_var(param_name, $2.linha); 
          }
      }
      '{' CMDs '}' 
      { 
          string func_body_label_def = $6.c[0]; 
          vector<string> nomes_params = $6.params; 
          vector<string> default_codes;
          default_codes.insert(default_codes.end(), $6.c.begin() + 1, $6.c.end());
          vector<string> codigo_corpo_cmds = $8.c; 
          vector<string> final_body_code;
          final_body_code.push_back(use_label(func_body_label_def) + $2.c[0] + ":"); 
          int code_idx = 0;
          for(int i = 0; i < nomes_params.size(); ++i) {
              string param_name = nomes_params[i];
              final_body_code.push_back(param_name); final_body_code.push_back("&");
              final_body_code.push_back(param_name);
              final_body_code.push_back("arguments"); final_body_code.push_back("@");
              final_body_code.push_back(to_string(i));
              final_body_code.push_back("[@]"); 
              final_body_code.push_back("=");
              final_body_code.push_back("^"); 
              if (code_idx >= default_codes.size()) continue;
              
              if (default_codes[code_idx] == "%%NO_DEFAULT%%") {
                  code_idx+=2;
              }
              else{
                string lbl_default_def = gera_label("param_default");
              string lbl_fim_def = gera_label("param_fim");
              final_body_code.push_back(param_name); final_body_code.push_back("@");
              final_body_code.push_back("undefined"); final_body_code.push_back("@");
              final_body_code.push_back("==");
              final_body_code.push_back(use_label(lbl_default_def)); 
              final_body_code.push_back("?");
              final_body_code.push_back(use_label(lbl_fim_def)); 
              final_body_code.push_back("#");
              final_body_code.push_back(lbl_default_def); 
              int default_code_start_index = final_body_code.size();
              while (code_idx < default_codes.size() && default_codes[code_idx] != "%%END_DEFAULT%%") {
                  final_body_code.push_back(default_codes[code_idx]);
                  code_idx++;
              }
              code_idx++; 

              final_body_code.insert(final_body_code.begin() + default_code_start_index, param_name);
              final_body_code.push_back("="); 
              final_body_code.push_back("^");
              
              final_body_code.push_back(lbl_fim_def); 
          }
              }
          final_body_code.insert(final_body_code.end(), codigo_corpo_cmds.begin(), codigo_corpo_cmds.end());
          final_body_code.push_back("undefined"); final_body_code.push_back("@");
          final_body_code.push_back("'&retorno'"); final_body_code.push_back("@");
          final_body_code.push_back("~");

          alinhamento_return.pop_back();
          symbolTableStack.pop_back(); 
          funcoes_code.insert(funcoes_code.end(), final_body_code.begin(), final_body_code.end());
          string func_body_label_name = use_label(func_body_label_def) + $2.c[0]; 
          
          $$.c.clear();
          $$.c.push_back($2.c[0]);                 
          $$.c.push_back("&");                 
          $$.c.push_back($2.c[0]);         
          $$.c.push_back("{}");                     
          $$.c.push_back("=");                         
          $$.c.push_back("'&funcao'");             
          $$.c.push_back(func_body_label_name);     
          $$.c.push_back("[=]");                    
          $$.c.push_back("^");                      
      }
    ;


expression_statement : E ';' { 
             if(!$1.c.empty()) $$.c = $1.c + "^"; 
         }
           ;

declaration_statement
    : LET   { current_decl_kind = "let";   } var_list ';' { $$ = $3; }
    | CONST { current_decl_kind = "const"; } var_list ';' { $$ = $3; }
    | VAR   { current_decl_kind = "var";   } var_list ';' { $$ = $3; }
    ;

for_init : LET var_list { $$ = $2; }
         | E_optional { $$.c = $1.c + "^"; }
         ;

E_optional : E | %empty { $$.c.clear(); };

param_list : %empty                 { $$.params.clear(); $$.c.clear(); }
           | param_list_nonempty    { $$ = $1; }
           | param_list_nonempty ','  { $$ = $1; }
           ;

param_list_nonempty : param_decl
                    | param_list_nonempty ',' param_decl {
                        $$ = $1;
                        $$.params.insert($$.params.end(), $3.params.begin(), $3.params.end());
                        $$.c.insert($$.c.end(), $3.c.begin(), $3.c.end());
                      }
                    ;


param_decl : ID { 
               $$.c.clear();
               $$.params.push_back($1.c[0]);
               $$.c.push_back("%%NO_DEFAULT%%");
               $$.c.push_back("%%END_DEFAULT%%");
             }
           | ID '=' E {
               $$.params.push_back($1.c[0]);
               $$.c = $3.c; 
               $$.c.push_back("%%END_DEFAULT%%");
             }
           ;

arg_list : %empty                 { $$.c.clear(); $$.params.clear(); }
         | arg_list_nonempty      { $$ = $1; }
         | arg_list_nonempty ','    { $$ = $1; }
         ;

arg_list_nonempty : E               {
                                        $$.c = $1.c; 
                                        $$.params.push_back("arg"); 
                                      }
                  | arg_list_nonempty ',' E {
                                        $$ = $1; 
                                        $$.c = $$.c + $3.c; 
                                        $$.params.push_back("arg"); 
                                      }
                  ;


var_list : var_decl ',' var_list { $$.c = $1.c + $3.c; }
         | var_decl
         ;

var_decl : ID
         {
           string var_name = $1.c[0];
           map<string, int>& currentScope = symbolTableStack.back();
           if (currentScope.count(var_name) == 0) {
               $$.c = $1.c + "&"; 
           } else {
               $$.c.clear(); 
           }
           declare_var(var_name, $1.linha);
         }
         | ID '=' E
         {
           string var_name = $1.c[0];
           map<string, int>& currentScope = symbolTableStack.back();
           if (currentScope.count(var_name) == 0) {
               $$.c = $1.c + "&" + $1.c + $3.c + "=" + "^";
           } else {
               $$.c = $1.c + $3.c + "=" + "^";
           }
           declare_var(var_name, $1.linha);
         }

LVALUE : ID { 
           $$.c = $1.c; 
           $$.esq.clear(); $$.dir.clear(); 
         }
       ;
LVALUEPROP : LVALUE '[' E ']'    { $$.c.clear(); $$.esq = $1.c + "@"; $$.dir = $3.c; }
           | LVALUE '.' ID      { $$.c.clear(); $$.esq = $1.c + "@"; $$.dir = $3.c; }
           | E '[' E ']'        { $$.c.clear(); $$.esq = $1.c; $$.dir = $3.c; } 
           | E '.' ID           { $$.c.clear(); $$.esq = $1.c; $$.dir = $3.c; }
           ;

E : LVALUE '=' E         { $$.c = $1.c + $3.c + "="; }
  | LVALUEPROP '=' E     { $$.c = $1.esq + $1.dir + $3.c + "[=]"; }
  
  | LVALUE MAIS_IGUAL E    { $$.c = $1.c + $1.c + "@" + $3.c + "+" + "="; }
  | LVALUEPROP MAIS_IGUAL E {
      string tB = gera_temp("esq"), tI = gera_temp("dir");
      $$.c = vector<string>{"<{"} + 
             tB + "&" + tB + $1.esq + "=" + "^" + 
             tI + "&" + tI + $1.dir + "=" + "^" + 
             tB + "@" + tI + "@" + 
             tB + "@" + tI + "@" + "[@]" + $3.c + "+" + 
             "[=]" + 
             "}>";
    }

  | MAIS_MAIS LVALUE %prec PRE_INC   { $$.c = $2.c + $2.c + "@" + "1" + "+" + "="; }
  | MENOS_MENOS LVALUE %prec PRE_DEC { $$.c = $2.c + $2.c + "@" + "1" + "-" + "="; }
  | MAIS_MAIS LVALUEPROP %prec PRE_INC
    { string tB = gera_temp("esq"), tI = gera_temp("dir");
      $$.c = vector<string>{"<{"} +
             tB + "&" + tB + $2.esq + "=" + "^" + 
             tI + "&" + tI + $2.dir + "=" + "^" + 
             tB + "@" + tI + "@" +                
             tB + "@" + tI + "@" + "[@]" + "1" + "+" + 
             "[=]" +                             
             "}>";
    }
  | MENOS_MENOS LVALUEPROP %prec PRE_DEC
    { string tB = gera_temp("esq"), tI = gera_temp("dir");
      $$.c = vector<string>{"<{"} +
             tB + "&" + tB + $2.esq + "=" + "^" + 
             tI + "&" + tI + $2.dir + "=" + "^" + 
             tB + "@" + tI + "@" + 
             tB + "@" + tI + "@" + "[@]" + "1" + "-" +
             "[=]" + 
             "}>";
    }

  | LVALUE MAIS_MAIS
    { $$.c = $1.c + "@" + $1.c + $1.c + "@" + "1" + "+" + "=" + "^"; }
  | LVALUE MENOS_MENOS
    { $$.c = $1.c + "@" + $1.c + $1.c + "@" + "1" + "-" + "=" + "^"; }

  | LVALUEPROP MAIS_MAIS
    { string esq = gera_temp("esq"); string dir = gera_temp("dir");
      $$.c = vector<string>{"<{"} 
           + esq + "&" + esq + $1.esq + "=" + "^"
           + dir + "&" + dir + $1.dir + "=" + "^"
           + esq + "@" + dir + "@" + "[@]"        
           + esq + "@" + dir + "@"             
           + esq + "@" + dir + "@" + "[@]"     
           + "1" + "+" + "[=]" + "^" + "}>";   
    }
  | LVALUEPROP MENOS_MENOS
    { string esq = gera_temp("esq"); string dir = gera_temp("dir");
      $$.c = vector<string>{"<{"} 
           + esq + "&" + esq + $1.esq + "=" + "^"
           + dir + "&" + dir + $1.dir + "=" + "^"
           + esq + "@" + dir + "@" + "[@]"        
           + esq + "@" + dir + "@"             
           + esq + "@" + dir + "@" + "[@]"     
           + "1" + "-" + "[=]" + "^" + "}>";   
    }

  | E '+' E              { $$.c = $1.c + $3.c + "+"; }
  | E '-' E              { $$.c = $1.c + $3.c + "-"; }
  | E '*' E              { $$.c = $1.c + $3.c + "*"; }
  | E '/' E              { $$.c = $1.c + $3.c + "/"; }
  | E '%' E              { $$.c = $1.c + $3.c + "%"; }
  | E '<' E              { $$.c = $1.c + $3.c + "<"; }
  | E '>' E              { $$.c = $1.c + $3.c + ">"; }
  | E IGUAL E            { $$.c = $1.c + $3.c + "=="; }
  | E ME_IG E            { $$.c = $1.c + $3.c + "<="; }
  | E MA_IG E            { $$.c = $1.c + $3.c + ">="; }
  | E DIF E              { $$.c = $1.c + $3.c + "!="; }
  | CDOUBLE              { $$.c = $1.c; }
  | CINT                 { $$.c = $1.c; }
  | CSTRING              { $$.c = $1.c; }
  | TRUE                 { $$.c = vector<string>{"true"}; }
  | FALSE                { $$.c = vector<string>{"false"}; }
  | LVALUE               { $$.c = $1.c + "@"; }
  | LVALUEPROP           { $$.c = $1.esq + $1.dir + "[@]"; }
  | '(' E ')'            { $$.c = $2.c; }
  | '{' '}'              { $$.c = vector<string>{"{}"}; }
  | '[' ']'              { $$.c = vector<string>{"[]"}; }
  | '-' E %prec UMINUS   { $$.c = vector<string>{"0"} + $2.c + "-"; }
  | E '(' arg_list ')'  
    {
      $$.c = $3.c + to_string($3.params.size()) + $1.c + "$"; 
    }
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
