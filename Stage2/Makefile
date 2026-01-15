CC := gcc
CFLAGS := -Wall -Wextra -O2 -g
LDFLAGS := -L. -lsig -lsem

# Shared library sources
LSRC := libsig.c libsem.c
LIB := libsig.so libsem.so

# Executable sources
SRC := client.c server.c register_update.c
EXE := client.exe server.exe register_update.exe

all: $(LIB) $(EXE)

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

# Build shared libraries
libsig.so: libsig.o
	$(CC) -shared -o $@ $^

libsem.so: libsem.o
	$(CC) -shared -o $@ $^

# Build executables
client.exe: client.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

server.exe: server.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

register_update.exe: register_update.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f *.o *.so *.exe


