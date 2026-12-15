rm -rf .dump
mkdir -p .dump
objdump -D build/brainfuck.o >> .dump/brainfuck.asm-decompiled
objdump -S build/brainfuck.o >> .dump/brainfuck.asm-source
objdump -t build/brainfuck.o >> .dump/brainfuck.asm-symbol
objdump -h build/brainfuck.o >> .dump/brainfuck.asm-header
objdump -r build/brainfuck.o >> .dump/brainfuck.asm-relocs
objdump -s build/brainfuck.o >> .dump/brainfuck.asm-contents
objdump -x build/brainfuck.o >> .dump/brainfuck.asm-allh