
CFLAGS= -MMD -g  -std=gnu99 -Wfatal-errors -Werror 

LIBRARY=libunittest.a

#compilers

CC=gcc

ifdef DEBUG
CFLAGS+= -g
else
CFLAGS+= -O3
endif

ifdef CLANG
CC=clang
CC=clang
endif

EXECUTABLE=libunittest.a
SRC=$(wildcard *.c)

OBJECTS = $(SRC:%.c=%.o)

$(EXECUTABLE): $(OBJECTS)
	ar rcs $@ $^ 

linecount:
	cat *.cpp *.c *.h | wc -l

clean:
	rm *.o
	rm *.d
	rm $(EXECUTABLE)

-include $(SRC:%.c=%.d)

