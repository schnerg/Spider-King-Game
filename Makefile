build_dir = build
exec = $(build_dir)/index.html
sources = $(wildcard src/*.c)
objects = $(sources:.c=.o)
cc = emcc

cflags = -O2 -std=c23 -Iinclude -Wall -Wextra -Wvla -sUSE_SDL=3 --use-port=sdl3_ttf
ldflags = -O2 -lm -sUSE_SDL=3 --use-port=sdl3_ttf --preload-file src/include/assets@assets --shell-file shell.html

$(exec): $(objects) | $(build_dir)
	$(cc) $(objects) $(ldflags) -o $(exec)

$(build_dir):
	mkdir -p $(build_dir)

src/%.o: src/%.c
	$(cc) -c $(cflags) $< -o $@

.PHONY: zip clean
zip: $(exec)
	cd $(build_dir) && zip -r ../spiderking-itch.zip .

clean:
	-rm -rf $(build_dir) spiderking-itch.zip src/*.o

