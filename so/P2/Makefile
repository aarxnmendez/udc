CC = gcc
CFLAGS = -g -Wall

p2: p2.c commands.o files.o list.o memory.o memtools.o simplelist.o
	@$(CC) -o p2 $(CFLAGS) p2.c commands.o files.o list.o memory.o memtools.o simplelist.o
	@rm -rf *.o p2.dSYM

commands.o: commands.c commands.h list.h files.h memory.h memtools.h simplelist.h
	@$(CC) -c $(CFLAGS) commands.c

files.o: files.c files.h simplelist.h
	@$(CC) -c $(CFLAGS) files.c

list.o: list.c list.h
	@$(CC) -c $(CFLAGS) list.c

memory.o: memory.c memory.h memtools.h files.h simplelist.h
	@$(CC) -c $(CFLAGS) memory.c

memtools.o: memtools.c memtools.h
	@$(CC) -c $(CFLAGS) memtools.c

simplelist.o: simplelist.c simplelist.h
	@$(CC) -c $(CFLAGS) simplelist.c

clean:
	@rm -rf p2 *.o p2.dSYM
