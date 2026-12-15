	section .text

	global _add_one
	global _add


_add_one:

	mov eax, edi
	add eax, 1
	ret


_add:
	mov eax, edi
	add eax, esi
	ret




;; ** strlen

;; 	size_t strlen(const char *s);

;; DESCRIPTION         top

;;        The strlen() function calculates the length of the string pointed
;;        to by s, excluding the terminating null byte ('\0').

;;        It is equivalent to

;;            strnul(s) - s

;; RETURN VALUE         top

;;        The strlen() function returns the number of bytes in the string
;;        pointed to by s.




	global _ft_strlen

	
_ft_strlen:
	mov rax, 0
	.loop:
	    cmp BYTE [rdi + rax], 0
	    je .ret_strlen
	    inc rax
	    jmp .loop

	.ret_strlen:
	    ret



	
;; ** strcpy

;; 	char *strcpy(char *restrict dst, const char *restrict src);

	
;; DESCRIPTION        

;;        strcpy()
;;               This function copies the string pointed to by src, into a
;;               string at the buffer pointed to by dst.  The programmer is
;;               responsible for allocating a destination buffer large
;;               enough, that is, strlen(src) + 1.

;;               It is equivalent to

;;                   stpcpy(dst, src), dst

;; RETURN VALUE

;;        These functions return dst.

	global _ft_strcpy

	
_ft_strcpy:
	xor rcx, rcx

	.loop:
	    mov dl,                  BYTE [rsi + rcx]
	    mov BYTE [rdi + rcx],    dl
	    cmp dl,                  0
	     
	    je .ret_strcpy
	    inc rcx
	    jmp .loop

	.ret_strcpy:
	    ret




;; ** strcmp (man 3 strcmp)

;; 	int strcmp(const char *s1, const char *s2);

;; DESCRIPTION   

;;        The strcmp() function compares the two strings s1 and s2, as if by
;;        calling memcmp(3).

;;        It is equivalent to

;;            memcmp(s1, s2, MIN(strlen(s1),strlen(s2))+1)

;; RETURN VALUE       

;;        See memcmp(3).
;;        ...
;;        The memcmp() function returns an integer less than, equal to, or
;;        greater than zero if the first n bytes of s1 is found,
;;        respectively, to be less than, to match, or be greater than the
;;        first n bytes of s2.

;;        For a nonzero return value, the sign is determined by the sign of
;;        the difference between the first pair of bytes (interpreted as
;;        unsigned char) that differ in s1 and s2.

;;        If n is zero, the return value is zero.


	global _ft_strcmp

	
_ft_strcmp:
	xor rcx, rcx

	.loop:
	    xor rax, rax
	    xor rdx, rdx 
	    mov al,                  BYTE [rdi + rcx]
	    mov dl,                  BYTE [rsi + rcx]
	    sub rax,                 rdx
	    jne .ret_strcmp
            
	    cmp dl,                  0
	    je .ret_strcmp

	    cmp BYTE [rdi + rcx],    0
	    je .ret_strcmp

	    inc rcx
	    jmp .loop

	.ret_strcmp:
	    ret

	
       

;; ** write (man 2 write)
;; ** read (man 2 read)
;; ** strdup (man 3 strdup, you can call to malloc)
;; ** calloc (man 3 calloc, you can call to malloc; you must detect and handle a size_t overflow in nmemb * size yourself, instead of relying on malloc to catch it)




    
	;;  parameter order:  RDI, RSI, RDX, RCX, R8, R9,

	

        ;;  instruction list https://www.nasm.us/doc/nasmaf.html

        ;;  saved registers: rbx, rsp, rbp, r12-r15 (if changed must be restored before return)
