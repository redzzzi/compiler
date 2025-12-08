all: main

main: y.tab.o lex.yy.o main.o ast.o
	gcc y.tab.o lex.yy.o main.o ast.o -o main

y.tab.o: y.tab.c y.tab.h ast.h
	gcc -c y.tab.c

lex.yy.o: lex.yy.c y.tab.h
	gcc -c lex.yy.c

main.o: main.c ast.h
	gcc -c main.c

ast.o: ast.c ast.h
	gcc -c ast.c

y.tab.c y.tab.h: ast.y ast.h
	bison -dy ast.y

lex.yy.c: token.l ast.h
	flex token.l

run: main
	./main

clean:
	rm -f y.tab.c y.tab.h lex.yy.c *.o main

zip: clean
	zip main.zip Makefile main.c ast.y ast.h ast.c token.l

