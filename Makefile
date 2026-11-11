exec = test.out
sources = $(wildcard src/*.c)
objects = $(sources:.c=.o)
flags = -g -lm -lSDL3 -lSDL3_image -lSDL3_ttf -std=c23 -Wall -Wextra -Wvla -g3 -fno-omit-frame-pointer #-fsanitize=address,undefined


$(exec): $(objects)
	gcc $(objects) $(flags) -o $(exec)

%.o: %.c include/%.h
	gcc -c $(flags) $< -o $@

clean:
	-rm *.out
	-rm src/*.o
