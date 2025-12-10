all: interpretador

interpretador: lex.yy.mdp.o mdp.cc yywrap.o
	g++ -Wall -std=c++17 lex.yy.mdp.o mdp.cc yywrap.o -o interpretador 

lex.yy.mdp.o: lex.yy.mdp.c 
	g++ -Wall -std=c++17 -c lex.yy.mdp.c 

lex.yy.mdp.c: mdp.l 
	lex -o lex.yy.mdp.c mdp.l 

# --- AQUI ESTÁ A CORREÇÃO ---
# Adicionamos 'extern "C"' para o linker encontrar a função corretamente
yywrap.o:
	echo 'extern "C" int yywrap() { return 1; }' > yywrap.cc
	g++ -Wall -std=c++17 -c yywrap.cc -o yywrap.o

clean:
	rm -f lex.yy.mdp.c lex.yy.mdp.o interpretador yywrap.cc yywrap.o