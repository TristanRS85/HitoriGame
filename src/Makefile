CFLAGS = -std=c11 -Wall -Wextra -g -O2
CPPFLAGS = -I../include -DDEBUG
LDFLAGS =

all: ../hitori

../hitori: ../build/hitori.o ../build/grid.o ../build/gridio.o ../build/heuristics.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

../build/hitori.o: ./hitori.c ../include/hitori.h ../include/grid.h ../include/gridio.h ../include/heuristics.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<

../build/grid.o: ./grid.c ../include/grid.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<

../build/gridio.o: ./gridio.c ../include/gridio.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<

../build/heuristics.o: ./heuristics.c ../include/heuristics.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<

clean:
	@rm -f ../build/*.o 