WORK_DIR := $(abspath .)
SRC = main.c # ./ext/glad/src/glad.c
BIN = run
CFLAGS = -std=c11 -Wall -Wextra -ggdb -I./ext -I./ext/glad/include
LINKS = -lm -lX11 -lXrandr -lXi -lGL -lGLX -lpthread -ldl -lglad
LINK_PATHS = -L./ -Wl,-rpath=$(WORK_DIR)

.PHONY = all
all: Makefile clear build exec

build:
	gcc $(CFLAGS) -o $(BIN) $(SRC) $(LINK_PATHS) $(LINKS)

exec:
	./$(BIN)

clear:
	clear
