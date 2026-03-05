CC = gcc
CFLAGS = -g -Wall
LDFLAGS = -lpthread -lrt 

SRC = dine.c dawdle.c dine_print.c
OBJ = dine.o dawdle.o dine_print.o

all: dine

# Link line
dine: $(OBJ)
	$(CC) $(CFLAGS) -o dine $(OBJ) $(LDFLAGS)

dawdle.o: dawdle.c dawdle.h
	$(CC) $(CFLAGS) -c dawdle.c -o dawdle.o
	
# Compilation rules for source files
dine.o: dine.c dine.h
	$(CC) $(CFLAGS) -c dine.c -o dine.o

dine_print.o: dine_print.c dine_print.h
	$(CC) $(CFLAGS) -c dine_print.c -o dine_print.o

# Clean target
clean:
	rm -f $(OBJ) $(TARGET)
