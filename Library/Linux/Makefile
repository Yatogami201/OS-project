# ================================
# Makefile para Linux
# ================================

# Compilador y banderas
CXX      = g++
CXXFLAGS = -Wall -Wextra -O2 -I./include -pthread
LDFLAGS  = -pthread

# Directorios
SRCDIR   = src
OBJDIR   = obj
LIBDIR   = lib
INCDIR   = include
BINDIR   = bin

# Archivos de salida
TARGET   = libProcesoPar.a
TEST_EXE = test_procesopar

# Archivos fuente
SOURCES  = $(wildcard $(SRCDIR)/*.cpp)
SOURCES  := $(filter-out $(SRCDIR)/main.cpp, $(SOURCES))
TEST_SRC = $(SRCDIR)/main.cpp

# Archivos objeto
OBJECTS  = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
TEST_OBJ = $(OBJDIR)/main.o

# ================================
# Reglas
# ================================

# Compilación completa
all: directories $(LIBDIR)/$(TARGET) $(BINDIR)/$(TEST_EXE)

# Crear directorios necesarios
directories:
	@mkdir -p $(OBJDIR) $(LIBDIR) $(BINDIR)

# Crear la biblioteca estática
$(LIBDIR)/$(TARGET): $(OBJECTS)
	@echo "Creando biblioteca estática..."
	@ar rcs $@ $^
	@echo "Biblioteca creada: $@"

# Compilar ejecutable de prueba
$(BINDIR)/$(TEST_EXE): $(TEST_OBJ) $(LIBDIR)/$(TARGET)
	@echo "Compilando programa de prueba..."
	@$(CXX) $(TEST_OBJ) -L$(LIBDIR) -lProcesoPar $(LDFLAGS) -o $@
	@echo "Ejecutable creado: $@"

# Compilar archivos objeto
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@echo "Compilando $<..."
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpiar archivos generados
clean:
	@echo "Limpiando archivos compilados..."
	@rm -rf $(OBJDIR)/*.o $(LIBDIR)/$(TARGET) $(BINDIR)/$(TEST_EXE)

# Ejecutar el programa de prueba
run: $(BINDIR)/$(TEST_EXE)
	@echo "Ejecutando prueba en Linux..."
	@./$(BINDIR)/$(TEST_EXE)

# Información del proyecto
info:
	@echo "=== Información Proyecto Linux ==="
	@echo "Compilador: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Biblioteca: $(LIBDIR)/$(TARGET)"
	@echo "Ejecutable: $(BINDIR)/$(TEST_EXE)"

.PHONY: all clean run directories info