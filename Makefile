
FILE_FORMAT := elf64      # LINUX
# FILE_FORMAT := macho64  # MACOS, also has to change 'function' names to add _ prefix on assembly code



play: libasm.a main.c
	etags main.c libasm.s
	cc -g main.c -o play -L . -lasm

libasm.a: libasm.o
	ar rcs libasm.a libasm.o

libasm.o: libasm.s
	nasm -g -f $(FILE_FORMAT) -o libasm.o libasm.s
