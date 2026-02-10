CC?=gcc
EXE?=geo
SRC_DIR?=./src
OBJ_DIR?=./obj
LIBRARIES?=-lcurl -lcjson
.PHONY: all clean

SRC:=$(wildcard $(SRC_DIR)/*.c)
OBJ:=$(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

all: $(EXE)

$(EXE): $(OBJ)
	$(CC) $^ -o $@ $(LDFLAGS) $(LIBRARIES)

$(OBJ): $(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) -c $^ -o $@ $(CPPFLAGS)

$(OBJ_DIR):
	mkdir -p $@

clean:
	$(RM) -rv $(OBJ_DIR) $(EXE)
