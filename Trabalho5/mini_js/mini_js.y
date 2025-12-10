%{
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

int line_num = 1, col_num = 1;

struct NodeData {
  vector<string> code;
  int line_num = 0;
  int col_num = 0;
  int num_args = 0;
  vector<vector<string>> defaults;
  bool has_return = false;
  bool has_decls = false; 
  vector<string> lhs;
  vector<string> rhs;
  set<string> used_vars;
  set<string> decl_vars;
  bool is_arrow = false;
  vector<vector<string>> args;

  void clear() {
    code.clear();
    line_num = 0;
    col_num = 0;
    num_args = 0;
    defaults.clear();
    has_return = false;
    has_decls = false;
    lhs.clear();
    rhs.clear();
    used_vars.clear();
    decl_vars.clear();
    is_arrow = false;
    args.clear();
  }
};

#define YYSTYPE NodeData

extern "C" int yylex();
int yyparse();
void yyerror(const char *);

map<string, int> global_vars = { {"undefined", 0} }; 
vector< map<string, int> > scopes; 
string cur_decl_type = "var"; 
vector<string> func_list; 
int func_depth = 0; 

void validate_ret() { 
    if (func_depth == 0) {
        fprintf(stderr, "Erro: Não é permitido 'return' fora de funções.\n");
        printf(".\n");
        exit(0);
    }
}

void err_undecl(string n) { 
    printf("Erro: a variável '%s' não foi declarada.\n", n.c_str());
    exit(1);
}

void err_dup(string n, int l) { 
    printf("Erro: a variável '%s' já foi declarada na linha %d.\n", n.c_str(), l);
    exit(1);
}

void add_var(string n, int l, string t) { 
    if (global_vars.count(n) > 0) {
        if (t == "let" || t == "const") {
            err_dup(n, global_vars[n]);
        }
    }
    global_vars[n] = l;
}

void verify_decl(string n) { 
    if (global_vars.find(n) != global_vars.end()) return;
    for (int i = scopes.size() - 1; i >= 0; i--) {
        if (scopes[i].find(n) != scopes[i].end()) return;
    }
    err_undecl(n);
}

set<string> get_all_vars() { 
    set<string> all;
    for (auto& p : global_vars) all.insert(p.first);
    for (auto& s : scopes) {
        for (auto& p : s) all.insert(p.first);
    }
    return all;
}

bool check_capture(string v, set<string>& locals, vector<vector<string>>& args) { 
    for (const auto& a : args) {
        string vn;
        if (a.size() == 1) vn = a[0];
        else if (a.size() == 2 && a.back() == "@") vn = a[0];
        else if (!a.empty() && a.back() == "[=]") vn = a[0];
        if (vn == v) return false;
    }
    if (locals.find(v) != locals.end()) return false;
    if (scopes.empty()) {
        if (global_vars.find(v) != global_vars.end()) return false;
    } else {
        if (scopes[0].find(v) != scopes[0].end()) return false;
    }
    set<string> all = get_all_vars();
    if (all.find(v) == all.end()) return false;
    if (v == "undefined" || v == "arguments") return false;
    return true;
}

vector<string> join_vecs( vector<string> a, vector<string> b ) {
  a.insert( a.end(), b.begin(), b.end() );
  return a;
}
vector<string> operator+( vector<string> a, vector<string> b ) { return join_vecs( a, b ); }
vector<string> operator+( vector<string> a, string b ) { a.push_back( b ); return a; }
vector<string> operator+( string a, vector<string> b ) { return vector<string>{ a } + b; }
vector<string> operator+( vector<string> a, const char* b ) { a.push_back( b ); return a; }
vector<string> operator+( const char* a, vector<string> b ) {
  vector<string> v = {a};
  v.insert( v.end(), b.begin(), b.end() );
  return v;
}

vector<string> resolve_labels( vector<string> inp ) { 
  map<string,int> lbls;
  vector<string> out;
  for( int i = 0; i < inp.size(); i++ ) 
    if( inp[i][0] == ':' ) lbls[inp[i].substr(1)] = out.size();
    else out.push_back( inp[i] );
  
  for( int i = 0; i < out.size(); i++ ) 
    if( lbls.count( out[i] ) > 0 ) out[i] = to_string(lbls[out[i]]);
    
  return out;
}

string gen_lbl( string p ) { 
  static int n = 0;
  return p + "_" + to_string( ++n ) + ":";
}

string gen_tmp( string n ) { 
    static int t = 0;
    return string("tmp_") + n + to_string(++t);
}

void print_code( vector<string> c ) { 
  for( string s : c ) cout << s << " ";
  cout << endl;  
}

%}

%token ID_TOKEN KW_IF KW_ELSE KW_LET KW_FOR KW_WHILE KW_FUNCTION KW_RETURN ASM_BLOCK KW_CONST KW_VAR
%token KW_TRUE KW_FALSE
%token NUM_DOUBLE STR_LITERAL NUM_INT
%token OP_AND OP_OR LE_OP GE_OP NE_OP EQ_OP
%token ADD_ASSIGN INC_OP DEC_OP
%token ARROW_OP

%nonassoc LOWER_THAN_ASSIGN
%right '=' ADD_ASSIGN
%right '?' ':'
%nonassoc '<' '>' LE_OP GE_OP EQ_OP NE_OP
%left OP_AND
%left OP_OR
%left '+' '-'
%left '*' '/' '%'
%right UMINUS PRE_INC PRE_DEC
%nonassoc INC_OP DEC_OP
%left '[' '.'
%left '('

%%

Start : Stmts { print_code( resolve_labels( $1.code + "." + func_list ) ); }
  ;
  
PushScope : { 
               scopes.push_back(global_vars);
               global_vars.clear();
               global_vars["undefined"] = 0;
             }
           ;
           
DeclKeyword : KW_LET    { cur_decl_type = "let"; }
        | KW_CONST  { cur_decl_type = "const"; }
        | KW_VAR    { cur_decl_type = "var"; }
        ;
        
Stmts : Stmts Stmt  
     { 
       if ($1.has_return) {
         $$ = $1;
       } else {
         $$.code = $1.code + $2.code;
         $$.has_return = $2.has_return;
         $$.has_decls = $1.has_decls || $2.has_decls;
       }
       $$.used_vars.insert($1.used_vars.begin(), $1.used_vars.end());
       $$.used_vars.insert($2.used_vars.begin(), $2.used_vars.end());
       $$.decl_vars.insert($1.decl_vars.begin(), $1.decl_vars.end());
       $$.decl_vars.insert($2.decl_vars.begin(), $2.decl_vars.end());
     }
     | Stmt { $$ = $1; }
     ;
     
Stmt : DeclKeyword Variables ';' 
    { 
      $$.code = $2.code; 
      $$.has_return = false; 
      $$.has_decls = true;
    }
    | IfStmt { $$ = $1; }
    | ForStmt { $$ = $1; $$.has_return = false; }
    | WhileStmt { $$ = $1; $$.has_return = false; }
    | Expression ';'
      {
         $$.code = $1.code + "^";
         $$.has_return = false;
         $$.has_decls = false;
         $$.used_vars = $1.used_vars;
      }
    | Expression ASM_BLOCK ';' 
      { 
        $$.code = $1.code + $2.code; 
        if (!$2.code.empty() && $2.code.back() == "undefined") {
             $$.code.push_back("^");
        }
        $$.has_return = false; 
        $$.has_decls = false; 
      }

    | ';' { $$.code.clear(); $$.has_return = false; $$.has_decls = false; }
    | '{' PushScope Stmts '}' 
      { 
        if ($3.has_return && $3.has_decls) {
            vector<string> cd = $3.code;
            int last_ret = -1;
            for (int i = cd.size() - 3; i >= 0; i--) {
                if (i + 2 < cd.size() && 
                    cd[i] == "'&retorno'" && 
                    cd[i+1] == "@" && 
                    cd[i+2] == "~") {
                    last_ret = i;
                    break;
                }
            }
            
            if (last_ret >= 0) {
                cd.insert(cd.begin() + last_ret, "}>");
                cd.insert(cd.begin(), "<{");
                $$.code = cd;
            } else {
                $$.code = "<{" + cd + "}>";
            }
        } else if ($3.has_return && !$3.has_decls) {
            $$.code = $3.code;
        } else {
            $$.code = "<{" + $3.code + "}>";
        }
        
        $$.has_return = $3.has_return;
        $$.has_decls = false;
        $$.used_vars = $3.used_vars;
        $$.decl_vars = $3.decl_vars;
        global_vars = scopes.back();
        scopes.pop_back();
      }
    | '{' '}' 
      { 
        $$.code.clear();
        $$.has_return = false;
        $$.has_decls = false;
      }
    | KW_FUNCTION ID_TOKEN '(' OptParams ')' 
    { 
      string fn = $2.code[0];
      add_var(fn, $2.line_num, "let"); 
      scopes.push_back(global_vars); 
      global_vars = map<string, int>(); 
      global_vars["undefined"] = 0;       
      func_depth++;
      
      for (size_t _i = 0; _i < $4.code.size(); ++_i) {
          add_var($4.code[_i], line_num, "let"); 
      }
    }
  '{' Stmts '}' 
    {
        string fn = $2.code[0];
        string flbl = gen_lbl(fn);
        string dflbl = ":" + flbl;

        $$.code = vector<string>{fn} + "&" +
               fn + "{}" + "=" + 
               "'&funcao'" + 
               flbl + 
               "[=]" + 
               "^";
        $$.has_return = false;
        $$.has_decls = false;

        vector<string> pcode;
        for(int i = 0; i < $4.code.size(); i++) {
            string pn = $4.code[i];
            
            pcode = pcode +
                         pn + "&" +
                         pn + "arguments" + "@" +
                         to_string(i) + "[@]" + "=" + "^";
            
            if (i < $4.defaults.size() && !$4.defaults[i].empty()) {
                string ldef = gen_lbl("fim_default");
                string dldef = ":" + ldef;
                
                pcode = pcode +
                             pn + "@" + 
                             "undefined" + "@" + 
                             "==" + 
                             "!" + 
                             ldef + "?" +
                             pn + 
                             $4.defaults[i] + 
                             "=" + "^" +
                             dldef;
            }
        }

        vector<string> bcode = $8.code;
        vector<string> dret;
        if (!$8.has_return) {
            dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
        }

        func_list = func_list +
            dflbl +
            pcode +
            bcode +
            dret;

        global_vars = scopes.back();
        scopes.pop_back();
        func_depth--;
    }
    | KW_RETURN Expression ';'
      { 
        validate_ret();
        $$.code = $2.code + "'&retorno'" + "@" + "~"; 
        $$.has_return = true;
        $$.has_decls = false;
        $$.used_vars = $2.used_vars;
      }
    | KW_RETURN ';'
      { 
        validate_ret();
        $$.code = vector<string>{"undefined"} + "@" + "'&retorno'" + "@" + "~"; 
        $$.has_return = true;
        $$.has_decls = false;
      }
    ;

OptParams : Parameters { $$ = $1; }
       | Parameters ',' { $$ = $1; }
       | { $$.code.clear(); }
       ;
           
Parameters : Parameters ',' ID_TOKEN 
      { 
        $$.code = $1.code + $3.code; 
        $$.defaults = $1.defaults;
        $$.defaults.push_back(vector<string>{}); 
      }
    | Parameters ',' ID_TOKEN '=' Expression 
      { 
        $$.code = $1.code + $3.code; 
        $$.defaults = $1.defaults;
        $$.defaults.push_back($5.code); 
      }
    | ID_TOKEN 
      { 
        $$ = $1; 
        $$.defaults.clear();
        $$.defaults.push_back(vector<string>{}); 
      }
    | ID_TOKEN '=' Expression 
      { 
        $$ = $1; 
        $$.defaults.clear();
        $$.defaults.push_back($3.code); 
      }
    ;

OptArguments : Arguments 
       { 
         $$.code = $1.code + to_string($1.num_args); 
         $$.num_args = $1.num_args; 
         $$.args = $1.args;
       }
     | Arguments ',' 
       { 
         $$.code = $1.code + to_string($1.num_args); 
         $$.num_args = $1.num_args; 
         $$.args = $1.args;
       }
     | { $$.code = vector<string>{"0"}; $$.num_args = 0; }
     ;

Arguments : Arguments ',' Expression 
      { 
        $$.code = $1.code + $3.code; 
        $$.num_args = $1.num_args + 1; 
        $$.used_vars = $1.used_vars;
        $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
        $$.args = $1.args;
        $$.args.push_back($3.code);
      }
      | Expression 
      { 
        $$ = $1; 
        $$.num_args = 1; 
        $$.args = vector<vector<string>>{$1.code};
      }
      ;

ArgumentsComma : ArgumentsComma ',' Expression
        {
          $$.code = $1.code + $3.code;
          $$.num_args = $1.num_args + 1;
          $$.used_vars = $1.used_vars;
          $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
          $$.args = $1.args;
          $$.args.push_back($3.code);
        }
        | Expression ',' Expression
        {
          $$.code = $1.code + $3.code;
          $$.num_args = 2;
          $$.used_vars = $1.used_vars;
          $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
          $$.args = vector<vector<string>>{$1.code, $3.code};
        }
        ;

ForStmt : KW_FOR '(' FirstExpr ';' Expression ';' Expression ')' Stmt 
    { string lend = gen_lbl( "fim_for" );
      string lcond = gen_lbl( "condicao_for" );
      string lcmd = gen_lbl( "comando_for" );
      string dlend = ":" + lend;
      string dlcond = ":" + lcond;
      string dlcmd = ":" + lcmd;
      
      $$.code = $3.code + dlcond +
             $5.code + lcmd + "?" + lend + "#" +
             dlcmd + $9.code + 
             $7.code + "^" + lcond + "#" +
             dlend;
    }
    ;

WhileStmt : KW_WHILE '(' Expression ')' Stmt
      {
        string lcond = gen_lbl( "while_cond" );
        string lbody = gen_lbl( "while_body" );
        string lend = gen_lbl( "while_fim" );
        string dlcond = ":" + lcond;
        string dlbody = ":" + lbody;
        string dlend = ":" + lend;

        $$.code = dlcond +   
               $3.code +             
               lbody + "?" +   
               lend + "#" +    
               dlbody +     
               $5.code +             
               lcond + "#" + 
               dlend;       
      }
    ;

FirstExpr : DeclKeyword Variables { $$.code = $2.code; }
       | Expression { $$.code = $1.code + "^"; }
       ;

Variables : VarDeclaration ',' Variables { $$.code = $1.code + $3.code; }
     | VarDeclaration
     ;

VarDeclaration : ID_TOKEN 
     { 
       string vn = $1.code[0];
       
       if (global_vars.count(vn) == 0) {
           $$.code = $1.code + "&";
       } else {
           $$.code.clear();
       }
       add_var(vn, $1.line_num, cur_decl_type);
       $$.decl_vars.insert(vn);
     }
   | ID_TOKEN '=' Expression
     { 
       string vn = $1.code[0];
       vector<string> ce = $3.code;

       if (global_vars.count(vn) == 0) {
           $$.code = $1.code + "&" + $1.code + ce + "=" + "^";
       } else {
           $$.code = $1.code + ce + "=" + "^";
       }
       add_var(vn, $1.line_num, cur_decl_type);
       $$.decl_vars.insert(vn);
       $$.used_vars = $3.used_vars;
     }
   ;
    
IfStmt : KW_IF '(' Expression ')' Stmt KW_ELSE Stmt
    { string ltrue = gen_lbl( "lbl_true" );
        string lend = gen_lbl( "lbl_fim_if" );
        string dltrue = ":" + ltrue;
        string dlend = ":" + lend;
    
        $$.code = $3.code + 
               ltrue + "?" + 
               $7.code + lend + "#" + 
               dltrue + $5.code + 
               dlend;
         }
       | KW_IF '(' Expression ')' Stmt
         {
           string ltrue = gen_lbl( "lbl_true" );
           string lend = gen_lbl( "lbl_fim_if" );
           string dltrue = ":" + ltrue;
           string dlend = ":" + lend;
           
           $$.code = $3.code +             
                  ltrue + "?" +    
                  lend + "#" +  
                  dltrue + 
                  $5.code +              
                  dlend;
         }
       ;
LeftValue : ID_TOKEN 
       { 
         $$.code = $1.code; 
         $$.lhs = $1.code; 
       } 
       { 
         $$.code = $1.code; 
         $$.lhs.clear(); 
         $$.rhs.clear();
         $$.used_vars.insert($1.code[0]);
       }
       ;

ObjectProperties : ObjectProperties ',' ObjectProperty
          {
            $$.code = $1.code + $3.code;
            $$.used_vars = $1.used_vars;
            $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
          }
          | ObjectProperty { $$ = $1; }
          ;

PropAccess : Expression '[' Expression ']' 
           { 
             $$.code.clear();
             $$.lhs = $1.code;
             $$.rhs = $3.code;
             $$.used_vars = $1.used_vars;
             $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
           }
           | Expression '.' ID_TOKEN  
           { 
             $$.code.clear();
             $$.lhs = $1.code;
             $$.rhs = vector<string>{"'" + $3.code[0] + "'"};
             $$.used_vars = $1.used_vars;
           }
           ;

ObjectProperty : ID_TOKEN ':' Expression
         {
           $$.code = vector<string>{"'" + $1.code[0] + "'"} + $3.code + "[<=]";
           $$.used_vars = $3.used_vars;
         }
         | ID_TOKEN ':' AnonFunction
         {
           $$.code = vector<string>{"'" + $1.code[0] + "'"} + $3.code + "[<=]";
           $$.used_vars = $3.used_vars;
         }
         ;

ArrayElements : ArrayElements ',' Expression
            {
              $$.code = $1.code + to_string($1.num_args) + $3.code + "[<=]";
              $$.num_args = $1.num_args + 1;
              $$.used_vars = $1.used_vars;
              $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
            }
            | Expression
            {
              $$.code = vector<string>{"0"} + $1.code + "[<=]";
              $$.num_args = 1;
              $$.used_vars = $1.used_vars;
            }
            ;

AnonFunction : KW_FUNCTION '(' OptParams ')' 
                {
                  scopes.push_back(global_vars); 
                  global_vars = map<string, int>(); 
                  global_vars["undefined"] = 0;
                  func_depth++;  
                  
                  for (size_t _i = 0; _i < $3.code.size(); ++_i) {
                      add_var($3.code[_i], line_num, "let"); 
                  }
                }
                '{' Stmts '}'
                {
                  string flbl = gen_lbl("anon");
                  string dflbl = ":" + flbl;
                  
                  set<string> outer = get_all_vars();
                  set<string> caps;
                  
                  for (auto& var : $7.used_vars) {
                      if ($7.decl_vars.find(var) == $7.decl_vars.end() &&
                          find($3.code.begin(), $3.code.end(), var) == $3.code.end() &&
                          outer.find(var) != outer.end() &&
                          var != "undefined" && var != "arguments") {
                          caps.insert(var);
                      }
                  }
                  
                  vector<string> cap_code;
                  if (!caps.empty()) {
                      cap_code.push_back("'captura'");
                      cap_code.push_back("{}");
                      for (auto& var : caps) {
                          cap_code.push_back("'" + var + "'");
                          cap_code.push_back(var);
                          cap_code.push_back("@");
                          cap_code.push_back("[<=]");
                      }
                      cap_code.push_back("[<=]");
                  }
                  
                  $$.code = vector<string>{"{}"} + 
                         "'&funcao'" + flbl + "[<=]";
                  
                  if (!caps.empty()) {
                      $$.code = $$.code + cap_code;
                  }
                  
                  $$.used_vars = caps;
                  
                  vector<string> pcode;
                  for(int i = 0; i < $3.code.size(); i++) {
                      string pn = $3.code[i];
                      
                      pcode = pcode +
                                   pn + "&" +
                                   pn + "arguments" + "@" +
                                   to_string(i) + "[@]" + "=" + "^";
                      
                      if (i < $3.defaults.size() && !$3.defaults[i].empty()) {
                          string ldef = gen_lbl("fim_default");
                          string dldef = ":" + ldef;
                          
                          pcode = pcode +
                                       pn + "@" + 
                                       "undefined" + "@" + 
                                       "==" + 
                                       "!" + 
                                       ldef + "?" +
                                       pn + 
                                       $3.defaults[i] + 
                                       "=" + "^" +
                                       dldef;
                      }
                  }

                  vector<string> bcode = $7.code;
                  vector<string> dret;
                  if (!$7.has_return) {
                      dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                  }

                  func_list = func_list +
                      dflbl +
                      pcode +
                      bcode +
                      dret;

                  global_vars = scopes.back();
                  scopes.pop_back();
                  func_depth--;
                }
              | ArrowFunction { $$ = $1; }
              ;

IncFuncDepth : { func_depth++; };

ArrowFunction : Expression ARROW_OP PushScope 
               {
                 $$.args = vector<vector<string>>{$1.code};
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     
                     if (!isalpha(vn[0]) && vn[0] != '_') {
                         printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str());
                         exit(1);
                     }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
               Expression
               {
                 $$.args = $4.args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $5.used_vars) {
                     if (check_capture(var, $5.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = $5.code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + pcode + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               | '(' ')' ARROW_OP PushScope 
               { $$.args.clear(); func_depth++; }
               Expression
               {
                 $$.args.clear();
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $6.used_vars) {
                     if (check_capture(var, $6.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 vector<string> bcode = $6.code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               | '(' ArgumentsComma ')' ARROW_OP PushScope 
               {
                 $$.args = $2.args;
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
               Expression
               {
                 $$.args = $6.args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $7.used_vars) {
                     if (check_capture(var, $7.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = $7.code + "'&retorno'" + "@" + "~";
                 func_list = func_list + dflbl + pcode + bcode;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               | Expression ARROW_OP '{' PushScope 
               {
                 vector<vector<string>> args = vector<vector<string>>{$1.code};
                 for (const auto& ac : args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
               Stmts '}'
               {
                 $$.args = vector<vector<string>>{$1.code};
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $6.used_vars) {
                     if (check_capture(var, $6.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = $6.code;
                 vector<string> dret;
                 if (!$6.has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + pcode + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               | '(' ')' ARROW_OP '{' PushScope 
               {
                 scopes.push_back(global_vars); 
                 global_vars = map<string, int>(); 
                 global_vars["undefined"] = 0;
                 func_depth++;
               }
               Stmts '}'
               {
                 $$.args.clear();
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $7.used_vars) {
                     if (check_capture(var, $7.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 vector<string> bcode = $7.code;
                 vector<string> dret;
                 if (!$7.has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               | '(' ArgumentsComma ')' ARROW_OP '{' PushScope 
               {
                 scopes.push_back(global_vars); 
                 global_vars = map<string, int>(); 
                 global_vars["undefined"] = 0;
                 vector<vector<string>> args = $2.args;
                 for (const auto& ac : args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     else { printf("Erro: Parâmetro inválido na função seta.\n"); exit(1); }
                     if (!isalpha(vn[0]) && vn[0] != '_') { printf("Erro: Nome de parâmetro inválido: %s\n", vn.c_str()); exit(1); }
                     add_var(vn, line_num, "let"); 
                 }
                 func_depth++;
               }
               Stmts '}'
               {
                 $$.args = $2.args;
                 string flbl = gen_lbl("arrow");
                 string dflbl = ":" + flbl;
                 set<string> caps;
                 for (auto& var : $8.used_vars) {
                     if (check_capture(var, $8.decl_vars, $$.args)) caps.insert(var);
                 }
                 vector<string> cap_code;
                 if (!caps.empty()) {
                     cap_code.push_back("'captura'");
                     cap_code.push_back("{}");
                     for (auto& var : caps) {
                         cap_code.push_back("'" + var + "'");
                         cap_code.push_back(var);
                         cap_code.push_back("@");
                         cap_code.push_back("[<=]");
                     }
                     cap_code.push_back("[<=]");
                 }
                 $$.code = vector<string>{"{}"} + "'&funcao'" + flbl + "[<=]";
                 if (!caps.empty()) $$.code = $$.code + cap_code;
                 $$.used_vars = caps;
                 vector<string> pcode;
                 int aidx = 0;
                 for (const auto& ac : $$.args) {
                     string vn;
                     if (ac.size() == 1) vn = ac[0];
                     else if (ac.size() == 2 && ac.back() == "@") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "[=]") vn = ac[0];
                     else if (!ac.empty() && ac.back() == "=") vn = ac[0];
                     pcode = pcode + vector<string>{vn} + "&" +
                         vn + "arguments" + "@" +
                         to_string(aidx) + "[@]" + "=" + "^";
                     aidx++;
                 }
                 vector<string> bcode = $8.code;
                 vector<string> dret;
                 if (!$8.has_return) dret = vector<string>{"undefined", "@", "'&retorno'", "@", "~"};
                 func_list = func_list + dflbl + pcode + bcode + dret;
                 global_vars = scopes.back();
                 scopes.pop_back();
                 func_depth--; 
               }
               ;

Expression : LeftValue '=' Expression
    { 
      $$.code = $1.code + $3.code + "=";
      $$.used_vars = $3.used_vars;
    }
  | Expression ADD_ASSIGN Expression
    { 
      if (!$1.rhs.empty()) { 
          string tB = gen_tmp("lhs"), tI = gen_tmp("rhs");
          $$.code = vector<string>{"<{"} + 
                 tB + "&" + tB + $1.lhs + "=" + "^" + 
                 tI + "&" + tI + $1.rhs + "=" + "^" + 
                 tB + "@" + tI + "@" + 
                 tB + "@" + tI + "@" + "[@]" + $3.code + "+" + 
                 "[=]" + "}>";
          $$.used_vars = $1.used_vars;
          $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
      } else if (!$1.lhs.empty()) { 
          $$.code = $1.lhs + $1.lhs + "@" + $3.code + "+" + "=";
          $$.used_vars = $1.used_vars;
          $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
      } else {
          yyerror("Invalid lvalue in +=");
      }
    }
  | Expression INC_OP
    {
      if (!$1.rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          $$.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + $1.lhs + "=" + "^" +
                 rhs + "&" + rhs + $1.rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "+" + "[=]" + "^" + "}>";
          $$.used_vars = $1.used_vars;
      } else if (!$1.lhs.empty()) {
          $$.code = $1.lhs + "@" + $1.lhs + $1.lhs + "@" + "1" + "+" + "=" + "^";
          $$.used_vars = $1.used_vars;
      } else {
          yyerror("Invalid lvalue in ++");
      }
    }
  | Expression DEC_OP
    { 
      if (!$1.rhs.empty()) {
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          $$.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + $1.lhs + "=" + "^" +
                 rhs + "&" + rhs + $1.rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "-" + "[=]" + "^" + "}>";
          $$.used_vars = $1.used_vars;
      } else if (!$1.lhs.empty()) { 
          $$.code = $1.lhs + "@" + $1.lhs + $1.lhs + "@" + "1" + "-" + "=" + "^" ;
          $$.used_vars = $1.used_vars;
      } else {
          yyerror("Invalid lvalue in --");
      }
    }
  | INC_OP Expression %prec PRE_INC
    { 
      if (!$2.rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          $$.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + $2.lhs + "=" + "^" +
                 rhs + "&" + rhs + $2.rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "+" +
                 "[=]" + "}>";
          $$.used_vars = $2.used_vars;
      } else if (!$2.lhs.empty()) { 
          $$.code = $2.lhs + $2.lhs + "@" + "1" + "+" + "=";
          $$.used_vars = $2.used_vars;
      } else {
          yyerror("Invalid lvalue in ++ (prefix)");
      }
    }
  | DEC_OP Expression %prec PRE_DEC
    { 
      if (!$2.rhs.empty()) { 
          string lhs = gen_tmp("lhs"); 
          string rhs = gen_tmp("rhs");
          $$.code = vector<string>{"<{"} +
                 lhs + "&" + lhs + $2.lhs + "=" + "^" +
                 rhs + "&" + rhs + $2.rhs + "=" + "^" +
                 lhs + "@" + rhs + "@" +
                 lhs + "@" + rhs + "@" + "[@]" +
                 "1" + "-" +
                 "[=]" + "}>";
          $$.used_vars = $2.used_vars;
      } else if (!$2.lhs.empty()) { 
          $$.code = $2.lhs + $2.lhs + "@" + "1" + "-" + "=";
          $$.used_vars = $2.used_vars;
      } else {
          yyerror("Invalid lvalue in -- (prefix)");
      }
    }
  | PropAccess '=' Expression  
    { 
      $$.code = $1.lhs + $1.rhs + $3.code + "[=]";
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
      $$.lhs = $1.lhs;
      $$.rhs = $1.rhs;
    }

  | Expression '?' Expression ':' Expression
    {
      string lfalse = gen_lbl("ternary_false");
      string lend = gen_lbl("ternary_end");
      string dlfalse = ":" + lfalse;
      string dlend = ":" + lend;
      
      $$.code = $1.code + lfalse + "?" + $5.code + lend + "#" + 
             dlfalse + $3.code + dlend;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
      $$.used_vars.insert($5.used_vars.begin(), $5.used_vars.end());
    }
  | Expression '<' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '>' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression LE_OP Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression GE_OP Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression EQ_OP Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression NE_OP Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression OP_AND Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression OP_OR Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '+' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '-' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '*' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '/' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '%' Expression
    { 
      $$.code = $1.code + $3.code + $2.code;
      $$.used_vars = $1.used_vars;
      $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | Expression '(' OptArguments ')' 
    { 
        $$.code = $3.code + $1.code + "$";
        $$.used_vars = $1.used_vars;
        $$.used_vars.insert($3.used_vars.begin(), $3.used_vars.end());
    }
  | NUM_DOUBLE { $$ = $1; }
  | NUM_INT { $$ = $1; }
  | STR_LITERAL { $$ = $1; }
  | KW_TRUE { $$ = $1; }
  | KW_FALSE { $$ = $1; }
  | LeftValue %prec LOWER_THAN_ASSIGN
    { 
      $$.code = $1.code + "@"; 
      $$.used_vars.insert( $1.code[0] );
      $$.lhs = $1.code; 
    }
  | PropAccess
    {
      $$.code = $1.lhs + $1.rhs + "[@]";
      $$.used_vars = $1.used_vars;
      $$.lhs = $1.lhs; 
      $$.rhs = $1.rhs;
    }
  | '(' Expression ')' 
    { 
      $$.code = $2.code;
      $$.used_vars = $2.used_vars;
      $$.lhs = $2.lhs; 
      $$.rhs = $2.rhs;
    }
  | '[' ']'
    { $$.code = vector<string>{"[]"}; }
  | '[' ArrayElements ']'
    { 
      $$.code = vector<string>{"[]"} + $2.code;
      $$.used_vars = $2.used_vars;
    }
  | '{' PushScope '}'
    { 
      $$.code = vector<string>{"{}"}; 
      global_vars = scopes.back();
      scopes.pop_back(); 
    }
  | '{' PushScope ObjectProperties '}'
    { 
      $$.code = vector<string>{"{}"} + $3.code;
      $$.used_vars = $3.used_vars;
      global_vars = scopes.back();
      scopes.pop_back(); 
    }
  | '-' Expression %prec UMINUS
    { 
      $$.code = vector<string>{"0"} + $2.code + "-";
      $$.used_vars = $2.used_vars;
    }
  | AnonFunction { $$ = $1; }
  | Expression ASM_BLOCK
    {
      $$.code = $1.code + $2.code;
      $$.used_vars = $1.used_vars;
    }
  ;
  
%%

#include "lex.yy.c"

void yyerror( const char* st ) {
  printf( "Erro de sintaxe: %s próximo a '%s' (linha %d, coluna %d)\n", st, yytext, line_num, col_num );
  exit(1);
}

int main( int argc, char* argv[] ) {
  yyparse();
  return 0;
}
