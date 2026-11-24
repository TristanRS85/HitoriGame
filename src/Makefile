CFLAGS = -std=c11 -Wall -Wextra -O2 -I../include 

debug: CFLAGS = -std=c11 -Wall -Wextra -g -O0 -DDEBUG -I../include
debug: ../hitori

all: ../hitori

test: ../test
	cd .. && ./test

../hitori: ../build/hitori.o ../build/grid.o ../build/gridio.o ../build/heuristics.o ../build/generate.o ../build/solver.o
	$(CC) $(CFLAGS) -o $@ $^

../build/hitori.o: ./hitori.c ../include/hitori.h ../include/grid.h ../include/gridio.h ../include/heuristics.h ../include/generate.h ../include/solver.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/grid.o: ./grid.c ../include/grid.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/gridio.o: ./gridio.c ../include/gridio.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/heuristics.o: ./heuristics.c ../include/heuristics.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/generate.o: ./generate.c ../include/generate.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/solver.o: ./solver.c ../include/solver.h
	$(CC) $(CFLAGS) -o $@ -c $<

../test: ../hitori ../build/test.o
	$(CC) $(CFLAGS) -o ../test ../build/test.o ./gridio.c ./grid.c ./heuristics.c ./generate.c ./solver.c

../build/test.o: ./test.c ../include/gridio.h ../include/grid.h ../include/heuristics.h ../include/generate.h ../include/solver.h
	mkdir -p ../build
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	@rm -f ../build/*.o

.PHONY: all debug test clean