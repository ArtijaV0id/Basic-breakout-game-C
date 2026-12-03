GCC = gcc
CFLAGS = -std=c99 -Wall -Wextra $(INCLUDE) $(LIBS)
INCLUDE = -I./include/
LIBS = ./lib/libraylib.a -lm -lX11 -Wl,-rpath,./lib/ 

build: ./src/main.c ./src/ball.c ./src/blocks.c ./src/platform.c
	$(GCC) $(CFALGS) $(INCLUDE) ./src/main.c ./src/ball.c ./src/blocks.c ./src/platform.c -o ./build/game $(LIBS)

make_folder:
	mkdir -p build

clear:
	rm -rfv ./build/game

run:
	./build/game