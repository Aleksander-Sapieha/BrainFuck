all: linux windows

linux:
	@mkdir -p build
	@g++ -std=c++26 -nostdlib -nostartfiles -o build/brainfuck src/bf.cpp

install: linux
	@install -m 755 build/brainfuck /usr/local/bin/brainfuck

clean:
	@rm -rf build