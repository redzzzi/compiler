all: main

main: y.tab.c lex.yy.c
	gcc y.tab.c lex.yy.c -o main

y.tab.c y.tab.h: expr.y
	bison -dy expr.y

lex.yy.c: num.l
	flex num.l

clean:
	rm -f y.tab.c y.tab.h main

zip: clean
	zip main.zip Makefile expr.y num.l

run: main
	./main
