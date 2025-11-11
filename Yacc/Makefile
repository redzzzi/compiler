all: main

main: y.tab.c
	gcc y.tab.c -o main

y.tab.c y.tab.h: expr.y
	bison -dy expr.y

clean:
	rm -f y.tab.c y.tab.h main

zip: clean
	zip main.zip Makefile expr.y

run: main
	./main
