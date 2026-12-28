# Compilador, opções de compilação, bibliotecas e nome do executável
CC = gcc
SANFLAGS = -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer 
CFLAGS = -Wall -Wextra -pedantic -std=c99 -MMD -MP $(SANFLAGS)
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
TARGET = main

# Arquivos fonte do projeto e seus objetos correspondentes
SRC = $(wildcard *.c)
OBJ = $(SRC:.c=.o)
DEP = $(SRC:.c=.d)

# Regra padrão: compila o executável final
all: $(TARGET)

# Cria o executável a partir dos arquivos objeto
$(TARGET): $(OBJ)
	$(CC) $(SANFLAGS) $(OBJ) -o $(TARGET) $(LIBS)

# Compila cada arquivo .c em .o usando as flags definidas
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

-include $(DEP)

# Remove arquivos de compilação gerados
clean:
	rm -f $(OBJ) $(DEP) $(TARGET)

.PHONY: all clean
