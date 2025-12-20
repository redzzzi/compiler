all: main

main: y.tab.o lex.yy.o main.o data.o tab.o code.o
	gcc y.tab.o lex.yy.o main.o data.o tab.o code.o -o main

y.tab.o: y.tab.c y.tab.h data.h tab.h code.h
	gcc -c y.tab.c

lex.yy.o: lex.yy.c y.tab.h data.h
	gcc -c lex.yy.c

main.o: main.c data.h tab.h code.h
	gcc -c main.c

data.o: data.c data.h
	gcc -c data.c

tab.o: tab.c tab.h data.h
	gcc -c tab.c

code.o: code.c code.h tab.h data.h
	gcc -c code.c

y.tab.c y.tab.h: parser.y data.h tab.h code.h
	bison -dy parser.y

lex.yy.c: token.l data.h
	flex token.l

run: main
	./main

clean:
	rm -f y.tab.c y.tab.h lex.yy.c *.o main

zip: clean
	zip main.zip Makefile main.c data.c data.h tab.c tab.h code.c code.h parser.y token.l
