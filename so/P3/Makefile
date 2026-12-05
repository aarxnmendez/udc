CC = gcc

DIRS = shell files memory process
CFLAGS = -g -Wall $(addprefix -I,$(DIRS))

vpath %.c $(DIRS)
vpath %.h $(DIRS)

OBJS = commands.o files.o list.o memory.o memtools.o path.o process.o \
       proctools.o simplelist.o

p3: p3.c $(OBJS)
	@$(CC) -o p3 $(CFLAGS) $^
	@rm -rf *.o p3.dSYM

commands.o: commands.c commands.h list.h files.h memory.h memtools.h path.h \
            process.h proctools.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

files.o: files.c files.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

list.o: list.c list.h
	@$(CC) -c $(CFLAGS) $<

memory.o: memory.c memory.h memtools.h files.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

memtools.o: memtools.c memtools.h
	@$(CC) -c $(CFLAGS) $<

path.o: path.c path.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

process.o: process.c process.h commands.h path.h proctools.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

proctools.o: proctools.c proctools.h simplelist.h
	@$(CC) -c $(CFLAGS) $<

simplelist.o: simplelist.c simplelist.h
	@$(CC) -c $(CFLAGS) $<

clean:
	@rm -rf p3 *.o p3.dSYM
