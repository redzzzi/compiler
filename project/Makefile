all: main

main: y.tab.o lex.yy.o main.o data.o env.o eval.o bop.o
	gcc y.tab.o lex.yy.o main.o data.o env.o eval.o bop.o -o main

y.tab.o: y.tab.c y.tab.h data.h env.h eval.h
	gcc -c y.tab.c

lex.yy.o: lex.yy.c y.tab.h data.h
	gcc -c lex.yy.c

main.o: main.c data.h env.h eval.h
	gcc -c main.c

data.o: data.c data.h
	gcc -c data.c

env.o: env.c env.h data.h
	gcc -c env.c

eval.o: eval.c eval.h env.h data.h
	gcc -c eval.c

bop.o: bop.c bop.h data.h
	gcc -c bop.c

y.tab.c y.tab.h: parser.y data.h env.h eval.h
	bison -dy parser.y

lex.yy.c: token.l data.h
	flex token.l

run: main
	./main

clean:
	rm -f y.tab.c y.tab.h lex.yy.c *.o main

zip: clean
	zip main.zip Makefile main.c data.c data.h env.c env.h eval.c eval.h parser.y token.l bop.c bop.h
