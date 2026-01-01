BIN_FILES = client-app server-mq
LIB_FILE = libclaves.so

CC = gcc
CFLAGS = -Wall -Werror -fPIC
LDFLAGS = -lrt -lpthread

all: $(LIB_FILE) $(BIN_FILES)

# Compilar el servidor
server-mq: server-mq.o kv-store.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Compilar la biblioteca compartida
libclaves.so: proxy-library.o
	$(CC) $(CFLAGS) -shared -o $@ $< $(LDFLAGS)

# Compilar el cliente (depende de libclaves.so)
client-app: client-app.o
	$(CC) $(CFLAGS) $< -o $@ -L. -lclaves $(LDFLAGS) -Wl,-rpath,.

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(BIN_FILES) *.o $(LIB_FILE)




