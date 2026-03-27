# Nombre del ejecutable final
TARGET = bridge_crossing

# Compilador
CC = gcc

# Banderas de compilación
CFLAGS = -Wall -pthread

# Archivos fuente
SRC = main.c

# Regla por defecto: compila el programa
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Regla para ejecutar el programa inmediatamente
run: $(TARGET)
	./$(TARGET)

# Limpiar archivos generados
clean:
	rm -f $(TARGET)