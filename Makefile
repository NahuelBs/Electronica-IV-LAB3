SRC_DIR = ./src
INC_DIR = ./inc
OBJ_DIR = ./build/obj
BIN_DIR = ./build/bin
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
OBJ_FILES = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o,$(SRC_FILES))

all: $(BIN_DIR) $(OBJ_DIR) $(OBJ_FILES)
	gcc -o $(BIN_DIR)/a.out $(OBJ_FILES)
	./$(BIN_DIR)/a.out

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	gcc -c $< -o $@ -I $(INC_DIR)

doc: 
	mkdir -p build/doc
	doxygen Doxyfile

