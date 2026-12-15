


play: libasm.a main.c
	cc -g main.c -o play -L . -lasm

libasm.a: libasm.o
	ar rcs libasm.a libasm.o

libasm.o: libasm.s
	nasm -g -f macho64 -o libasm.o libasm.s
