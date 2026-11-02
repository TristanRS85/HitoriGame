CFLAGS = -std=c11 -Wall -Wextra -O2 -I../include 

debug: CFLAGS = -std=c11 -Wall -Wextra -g -O0 -DDEBUG -I../include
debug: ../hitori

all: ../hitori

../hitori: ../build/hitori.o ../build/grid.o ../build/gridio.o ../build/heuristics.o
	$(CC) $(CFLAGS) -o $@ $^

../build/hitori.o: ./hitori.c ../include/hitori.h ../include/grid.h ../include/gridio.h ../include/heuristics.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/grid.o: ./grid.c ../include/grid.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/gridio.o: ./gridio.c ../include/gridio.h
	$(CC) $(CFLAGS) -o $@ -c $<

../build/heuristics.o: ./heuristics.c ../include/heuristics.h
	$(CC) $(CFLAGS) -o $@ -c $<

clean:
	@rm -f ../build/*.o 