main: main.c
	cc -std=c11 -Werror \
	-I./deps/raylib//include \
	src/implementation/util.c \
	-o main main.c \
	-L./deps/raylib/lib -lraylib
	./main