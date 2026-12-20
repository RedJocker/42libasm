
FILE_FORMAT := elf64      # LINUX
# FILE_FORMAT := macho64  # MACOS, also has to change 'function' names to add _ prefix on assembly code

NAME = libasm.a

all: test

test: $(NAME) main.c
	etags main.c libasm.s
	cc -g main.c -o test -L . -lasm

$(NAME): libasm.o
	ar rcs $(NAME) libasm.o

libasm.o: libasm.s
	nasm -g -f $(FILE_FORMAT) -o libasm.o libasm.s

re: fclean all

clean:
	-@rm ./libasm.o ./test

fclean: clean
	-@rm ./$(NAME)
