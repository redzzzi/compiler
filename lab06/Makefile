all: main

main: y.tab.c lex.yy.c
	gcc y.tab.c lex.yy.c -o main

y.tab.c y.tab.h: calc.y
	bison -dy calc.y

lex.yy.c: calc.l
	flex calc.l

clean:
	rm -f y.tab.c y.tab.h lex.yy.c main

zip: clean
	rm -f main.zip
	zip main.zip Makefile calc.y calc.l

run: main
	./main
