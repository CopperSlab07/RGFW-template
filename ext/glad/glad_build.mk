SRC = src/glad.c
MID = glad.o
OUT = libglad.so
CFLAGS = -std=c11 -Wall -Wextra -ggdb -I./include
#LINKERS = -lGL -lX11 -lGLU -lOpenGL

build_glad:
	gcc $(CFLAGS) -fPIC -c $(SRC)
	gcc $(CFLAGS) -shared -o $(OUT) $(MID)
	rm $(MID)
	mv $(OUT) ../../
