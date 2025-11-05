%{

#include <iostream>
#include <string>
#include <stdio.h>

using namespace std;

enum TOKEN { 
    _ID = 256, _NUM_INT, _NUM_FLOAT, _STRING, _PRINT, _EOF_TOKEN 
};

int lookahead;
string lexema;

void V(); 
void A(); 
void PRINT(); 
void E(); 
void E_linha();
void T(); 
void T_linha(); 
void POW(); 
void FAT2(); 
void FAT(); 
void U();
void F(); 
void ARGS();

#define p(s) printf("%s ", s)

void error(const string& msg) {
    cerr << "Erro sintatico na linha " << yylineno << ": " << msg << endl;
    exit(1);
}

int yylex();

void match(int expected_token) {
    if (lookahead == expected_token) {
        lookahead = yylex();
    } else {
        error("Token inesperado.");
    }
}

%}

DIGITO              [0-9]
LETRA               [a-zA-Z]
ID_START            ({LETRA}|_)
ID_CHARS            ({LETRA}|{DIGITO}|_)
ID                  {ID_START}{ID_CHARS}*

NUM_INT             {DIGITO}+
NUM_FLOAT           {DIGITO}+\.{DIGITO}*

STRING              \"([^"\\]|\\.|\"\")*\"
PRINT_KW            [pP][rR][iI][nN][tT]

%%

[ \t\r]+            { /* Ignora espaços */ }
\n                  { yylineno++; }

{PRINT_KW}          { return _PRINT; }

{STRING}            { lexema = yytext; return _STRING; } 
{NUM_FLOAT}         { lexema = yytext; return _NUM_FLOAT; }
{NUM_INT}           { lexema = yytext; return _NUM_INT; }
{ID}                { lexema = yytext; return _ID; }
.                   { return yytext[0]; }

%%

void V() {
    if (lookahead == _ID) { 
        A(); 
        match(';'); 
        V(); 
    } 
    else if (lookahead == _PRINT) { 
        PRINT(); 
        match(';'); 
        V(); 
    }
}

void A() {
    string id_name = lexema;
    match(_ID); 
    p(id_name.c_str());
    match('='); 
    E(); 
    printf("= ^ ");
}

void PRINT() {
    match(_PRINT); 
    E(); 
    printf("print # ");
}

void E() { 
    T(); 
    E_linha(); 
}

void E_linha() {
    if (lookahead == '+') { 
        match('+'); 
        T(); 
        p("+"); 
        E_linha();
    } 
    else if (lookahead == '-') { 
        match('-'); 
        T(); 
        p("-"); 
        E_linha(); 
    }
}

void T() { 
    U(); 
    T_linha(); 
}

void T_linha() {
    if (lookahead == '*') { 
        match('*'); 
        U(); 
        p("*"); 
        T_linha(); 
    } 
    else if (lookahead == '/') { 
        match('/'); 
        U(); 
        p("/"); 
        T_linha(); 
    }
}

void U() {
    if (lookahead == '-') {
        match('-');
        p("0");
        U(); 
        p("-");
    } else if (lookahead == '+') {
        match('+');
        U(); 
    } else {
        POW();
    }
}

void POW() {
    FAT(); 
    if (lookahead == '^') {
        match('^');
        POW();
        p("power #");
    }
}

void FAT() {
    F();
    while (lookahead == '!') {
        match('!');
        p("fat #");
    }
}

void F() {
    if (lookahead == _NUM_INT || lookahead == _NUM_FLOAT) {
        p(lexema.c_str()); match(lookahead);
    } 
    else if (lookahead == _STRING) {
    p(lexema.c_str()); 
    match(_STRING);
    } 
    else if (lookahead == _ID) {
        string id_name = lexema; 
        match(_ID);
        if (lookahead == '(') { 
            match('(');
            if (lookahead != ')') { ARGS(); }
            match(')');
            string func_call = id_name + " #"; 
            p(func_call.c_str());
        } 
        else { 
            string var_access = id_name + " @"; 
            p(var_access.c_str());
        }
    } 
    else if (lookahead == '(') {
        match('('); 
        E(); 
        match(')');
    } 
    else {
        error("Fator inesperado");
    }
}

void ARGS() {
    E();
    while (lookahead == ',') {
        match(',');
        E();
    }
}

int main() {
    lookahead = yylex();
    V();
    return 0;
}

int yywrap() {
    return 1;
}