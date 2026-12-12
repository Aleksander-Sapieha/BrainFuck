all: linux

linux:
	@mkdir -p build
	@nasm -f elf64 -o build/brainfuck.o src/bfc.asm
	@ld -o build/brainfuck build/brainfuck.o

install: linux
	@install -m 755 build/brainfuck /usr/local/bin/brainfuck

clean:
	@rm -rf build