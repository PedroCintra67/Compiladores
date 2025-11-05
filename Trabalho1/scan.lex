%{
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string lexema;
%}

D           [0-9]
L           [a-zA-Z_]

WS          [ \n\t\r]

ID          ({L}|$)({L}|{D}|$)*

INT         {D}+

FLOAT       {D}+\.{D}*([Ee][+\-]?{D}+)?|\.{D}+([Ee][+\-]?{D}+)?|{D}+[Ee][+\-]?{D}+

FOR         [Ff][Oo][Rr]

IF          [Ii][Ff]

COMENTARIO  \/\*[^*]*\*+([^/*][^*]*\*+)*\/

COMENTARIO2 \/\/[^\n\r\t]*

STRING      (\"([^\\"\n]|\\.|"")*\")|(\'([^\\'\n]|\\.|'')*\')

STRING2     \`([^\\`]|\\.)*\`

%%

{WS}        { }

{FOR}       { lexema = yytext; return _FOR; }

{IF}        { lexema = yytext; return _IF; }

{FLOAT}     { lexema = yytext; return _FLOAT; }

{INT}       { lexema = yytext; return _INT; }

{ID}        { 
    
    lexema = yytext;  
    int cifrao = 0;
    int valido = 1;
    for(size_t i = 0; i < lexema.size(); i ++){
        if(lexema[i] == '$'){
            cifrao += 1;
            if((cifrao > 1)|(i>0)){
                valido = 0;
                printf ( "Erro: Identificador invalido: %s\n", lexema.c_str() );
                break;
            }
        }
    }
    if(valido == 1){
        return _ID;
    }
}


">="        { lexema = yytext; return _MAIG; }
"<="        { lexema = yytext; return _MEIG; }
"=="        { lexema = yytext; return _IG; }
"!="        { lexema = yytext; return _DIF; }

{COMENTARIO}    { lexema = yytext; return _COMENTARIO; }

{COMENTARIO2}   { lexema = yytext; return _COMENTARIO; }

{STRING}       { 
    
    lexema = yytext; 
    cout << lexema << endl;
    string temp;
    if(lexema[0] == '\''){
        temp += lexema[0];
        for(size_t i = 1; i < lexema.size(); i++){
            if(lexema[i] != '\''){
                if(lexema[i] == '\\'){
                    if(lexema[i+1] == '\''){
                        temp += lexema[i+1];
                        i += 1;
                    }
                    else{
                        temp += lexema[i];
                    }
                }
                else{
                    temp += lexema[i];
                }
            }
            else{
                if(i != lexema.size()-1){
                    if(lexema[i+1] == '\''){
                        temp += lexema[i+1];
                        i += 1;
                    }
                    else{
                        temp += lexema[i];
                        break;
                    }
                }
                else{
                    temp+= lexema[i];
                    break;
                }
            }
        }
    }
    else if(lexema[0] == '"'){
        temp += lexema[0];
        for(size_t i = 1; i < lexema.size(); i++){
            if(lexema[i] != '"'){
                if(lexema[i] == '\\'){
                    if(lexema[i+1] == '"'){
                        temp += lexema[i+1];
                        i += 1;
                    }
                    else{
                        temp += lexema[i];
                    }
                }
                else{
                    temp += lexema[i];
                }
            }
            else{
                if(i != lexema.size()-1){
                    if(lexema[i+1] == '"'){
                        temp += lexema[i+1];
                        i += 1;
                    }
                    else{
                        temp += lexema[i];
                        break;
                    }
                }
                else{
                    temp+= lexema[i];
                    break;
                }
            }
        }
    }
    lexema = temp;
    lexema = lexema.substr(1, lexema.length() - 2); 
    return _STRING; 
}

{STRING2}        { 
    
    lexema = yytext; 
    string temp(yytext);
    size_t abre_chaves = -1;
    size_t fecha_chaves = -1;
    string lexema1;
    string lexema2;
    string lexema3;
    int expr = 0;
    for(size_t i = 0; i < lexema.size()-1; i ++){
        if((lexema[i] == '$') && (lexema[i+1] == '{')){
            abre_chaves = i+1;
            expr = 1;
            break;
        }
    }
    for(size_t i = abre_chaves; i < lexema.size(); i ++){
        if(lexema[i] == '}'){
            fecha_chaves = i;
        }
    }
    lexema1 = lexema.substr(1, abre_chaves - 2);
    lexema2 = lexema.substr(abre_chaves + 1, fecha_chaves - abre_chaves - 1);
    if(expr == 1){
        printf ( "%d %s\n", _STRING2, lexema1.c_str() );
        printf ( "%d %s\n", _EXPR, lexema2.c_str() );
        lexema3 = lexema.erase(0, fecha_chaves + 1);
        lexema3.pop_back();
        lexema = lexema3;
        return _STRING2;
    }
    else{
        lexema = lexema.substr(1, lexema.length() - 2); 
        return _STRING2;
    }
}

.           { lexema = yytext; return *yytext; }

%%