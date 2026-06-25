game: ./src/main.c
	gcc -std=c99 -Wall \
	-I./include/ \
	./src/main.c \
	./lib/libraylib.a \
	 -lm -lX11 \
	-Wl,-rpath,./lib/ \
	-o ./build/game \
	&& ./build/game