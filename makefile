all: linux windows

linux:
	@mkdir -p build
	@g++ -std=c++26 -o build/brainfuck src/main.cpp

windows:
	@mkdir -p build
	@x86_64-w64-mingw32-g++ -std=c++26 -o build/brainfuck.exe src/main.cpp

install: linux
	@install -m 755 build/brainfuck /usr/local/bin/brainfuck

clean:
	@rm -rf build