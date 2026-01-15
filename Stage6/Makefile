CC := gcc
CFLAGS = -Wall -Wextra -O2 -g
LDFLAGS := -L. -lsig -lsem -lsock -lpthread

LSRC := $(wildcard lib*.c)
LIB := $(LSRC:.c=.so)
SRC := $(filter-out ${LSRC}, $(wildcard *.c))
EXE := $(SRC:.c=.exe)

all: ${LIB} ${EXE}

%.so: %.o
	${CC} ${CFLAGS} -fPIC -shared $^ -o $@

%.exe: %.o
	${CC} ${CFLAGS} -o $@ $^ ${LDFLAGS}

clean:
	rm -f *.so *.o *.exe

