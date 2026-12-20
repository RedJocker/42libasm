	section .text

add_one:

	mov eax, edi
	add eax, 1
	ret


add:
	mov eax, edi
	add eax, esi
	ret




;; ** strlen

;;      size_t strlen(const char *s);

;; DESCRIPTION         top

;;        The strlen() function calculates the length of the string pointed
;;        to by s, excluding the terminating null byte ('\0').

;;        It is equivalent to

;;            strnul(s) - s

;; RETURN VALUE         top

;;        The strlen() function returns the number of bytes in the string
;;        pointed to by s.



	global ft_strlen


ft_strlen:
	mov rax, 0
	.loop:
	    cmp BYTE [rdi + rax], 0
	    je .ret_strlen
	    inc rax
	    jmp .loop

	.ret_strlen:
	    ret

;; ** strcpy

;;      char *strcpy(char *restrict dst, const char *restrict src);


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

	global ft_strcpy


ft_strcpy:
	xor rcx, rcx

	.loop:
	    mov dl,                  BYTE [rsi + rcx]
	    mov BYTE [rdi + rcx],    dl
	    cmp dl,                  0

	    je .ret_strcpy
	    inc rcx
	    jmp .loop

	.ret_strcpy:
	    mov rax, rdi
	    ret




;; ** strcmp (man 3 strcmp)

;;      int strcmp(const char *s1, const char *s2);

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


	global ft_strcmp


ft_strcmp:
	xor rcx, rcx

	.loop:
	    xor rax, rax
	    xor rdx, rdx
	    mov al,                  BYTE [rdi + rcx]
	    mov dl,                  BYTE [rsi + rcx]
	    cmp rax,                 rdx
	    jne .ret_strcmp

	    cmp dl,                  0
	    je .ret_strcmp

	    cmp al,                  0
	    je .ret_strcmp

	    inc rcx
	    jmp .loop

	.ret_strcmp:
	    sub rax, rdx
	    ret


;; ** write (man 2 write)

;;	ssize_t write(int fd, const void buf[.count], size_t count);

;; DESCRIPTION
;;        write() writes up to count bytes from the buffer starting at buf to the
;;        file referred to by the file descriptor fd.

;;        The  number  of  bytes  written may be less than count if, for example,
;;        there is insufficient space on the underlying physical medium,  or  the
;;        RLIMIT_FSIZE  resource  limit is encountered (see setrlimit(2)), or the
;;        call was interrupted by a signal handler after having written less than
;;        count bytes.  (See also pipe(7).)

;;        For a seekable file (i.e., one to which lseek(2) may  be  applied,  for
;;        example,  a  regular  file) writing takes place at the file offset, and
;;        the file offset is incremented by the number of bytes actually written.
;;        If the file was open(2)ed with O_APPEND, the file offset is  first  set
;;        to the end of the file before writing.  The adjustment of the file off‐
;;        set and the write operation are performed as an atomic step.

;;        POSIX  requires  that  a  read(2)  that  can be proved to occur after a
;;        write() has returned will return the  new  data.   Note  that  not  all
;;        filesystems are POSIX conforming.

;;        According to POSIX.1, if count is greater than SSIZE_MAX, the result is
;;        implementation-defined; see NOTES for the upper limit on Linux.

;; RETURN VALUE
;;        On  success,  the number of bytes written is returned.  On error, -1 is
;;        returned, and errno is set to indicate the error.

;;        Note that a successful write() may transfer  fewer  than  count  bytes.
;;        Such partial writes can occur for various reasons; for example, because
;;        there was insufficient space on the disk device to write all of the re‐
;;        quested bytes, or because a blocked write() to a socket, pipe, or simi‐
;;        lar  was interrupted by a signal handler after it had transferred some,
;;        but before it had transferred all of the requested bytes.  In the event
;;        of a partial write, the caller can make another write() call to  trans‐
;;        fer the remaining bytes.  The subsequent call will either transfer fur‐
;;        ther bytes or may result in an error (e.g., if the disk is now full).

;;        If  count is zero and fd refers to a regular file, then write() may re‐
;;        turn a failure status if one of the errors below is  detected.   If  no
;;        errors are detected, or error detection is not performed, 0 is returned
;;        without  causing any other effect.  If count is zero and fd refers to a
;;        file other than a regular file, the results are not specified.

	global ft_write
	extern __errno_location

ft_write:
	mov rax, 1
	syscall
	cmp rax, 0
	jl .write_error
	ret
	.write_error:
	    neg rax
	    push rax
	    call __errno_location wrt ..plt
	    pop rcx
	    mov [rax], ecx
	    mov rax, -1
	    ret



;; ** read (man 2 read)

;;      ssize_t read(int fd, void buf[.count], size_t count)

;; DESCRIPTION
;;        read()  attempts to read up to count bytes from file descriptor fd into
;;        the buffer starting at buf.

;;        On files that support seeking, the read operation commences at the file
;;        offset, and the file offset is incremented by the number of bytes read.
;;        If the file offset is at or past the end of file, no  bytes  are  read,
;;        and read() returns zero.

;;        If count is zero, read() may detect the errors described below.  In the
;;        absence of any errors, or if read() does not check for errors, a read()
;;        with a count of 0 returns zero and has no other effects.

;;        According to POSIX.1, if count is greater than SSIZE_MAX, the result is
;;        implementation-defined; see NOTES for the upper limit on Linux.

;; RETURN VALUE
;;        On success, the number of bytes read is returned (zero indicates end of
;;        file),  and the file position is advanced by this number.  It is not an
;;        error if this number is smaller than the  number  of  bytes  requested;
;;        this  may happen for example because fewer bytes are actually available
;;        right now (maybe because we were close to end-of-file,  or  because  we
;;        are reading from a pipe, or from a terminal), or because read() was in‐
;;        terrupted by a signal.  See also NOTES.

;;        On  error,  -1 is returned, and errno is set to indicate the error.  In
;;        this case, it is left unspecified whether the file  position  (if  any)
;;        changes.

	extern __errno_location
	global ft_read


ft_read:
	mov rax, 0
	syscall
	cmp rax, 0
	jl .read_error
	ret
	.read_error:
	    neg rax
	    push rax
	    call __errno_location wrt ..plt
	    pop rcx
	    mov [rax], ecx
	    mov rax, -1
	    ret

;; ** strdup (man 3 strdup, you can call to malloc)

;;        char *strdup(const char *s);


;; DESCRIPTION
;;        The  strdup() function returns a pointer to a new string which is a du‐
;;        plicate of the string s.  Memory for the new string  is  obtained  with
;;        malloc(3), and can be freed with free(3).

;; RETURN VALUE
;;        On success, the strdup() function returns a pointer to  the  duplicated
;;        string.  It returns NULL if insufficient memory was available, with er‐
;;        rno set to indicate the error.

;; ERRORS
;;        ENOMEM Insufficient memory available to allocate duplicate string.

	extern malloc
	global ft_strdup


ft_strdup:
	push r12
	push r13
	mov r12, rdi

	call ft_strlen
	inc rax
	mov r13, rax
	;; r12 *in_buffer, r13 len

	mov rdi, r13
	call malloc wrt ..plt
	;; rax out_buffer

	mov rdi, rax
	mov rsi, r12
	call ft_strcpy

	pop r13
	pop r12
	ret

;; ** calloc (man 3 calloc, you can call to malloc; you must detect and handle a size_t overflow in nmemb * size yourself, instead of relying on malloc to catch it)


;;
;;        void *calloc(size_t nmemb, size_t size);


;; DESCRIPTION


;;    calloc()
;;        The calloc() function allocates memory for an array of  nmemb  elements
;;        of  size bytes each and returns a pointer to the allocated memory.  The
;;        memory is set to zero.  If nmemb or size is 0, then calloc() returns  a
;;        unique pointer value that can later be successfully passed to free().

;;        If  the  multiplication of nmemb and size would result in integer over‐
;;        flow, then calloc() returns an error.  By contrast, an integer overflow
;;        would not be detected in the following call to malloc(), with  the  re‐
;;        sult that an incorrectly sized block of memory would be allocated:

;;            malloc(nmemb * size);



;; RETURN VALUE
;;        The  malloc(), calloc(), realloc(), and reallocarray() functions return
;;        a pointer to the allocated memory, which is suitably  aligned  for  any
;;        type  that fits into the requested size or less.  On error, these func‐
;;        tions return NULL and set errno.   Attempting  to  allocate  more  than
;;        PTRDIFF_MAX bytes is considered an error, as an object that large could
;;        cause later pointer subtraction to overflow.

;; ERRORS
;;        calloc(),  malloc(),  realloc(),  and  reallocarray() can fail with the
;;        following error:

;;        ENOMEM Out of memory.  Possibly, the application hit the  RLIMIT_AS  or
;;               RLIMIT_DATA  limit  described  in  getrlimit(2).  Another reason
;;               could be that the number  of  mappings  created  by  the  caller
;;               process      exceeded      the      limit      specified      by
;;               /proc/sys/vm/max_map_count.


	global ft_calloc


ft_calloc:
	push r12
	mov r12, rdi
	mov rcx, rsi
	imul r12, rcx
	jo .ret_overflow

	mov rdi, r12
	call malloc wrt ..plt
	mov rcx, 0
	.loop:
		cmp rcx, r12
		jge .ret_ok
		mov BYTE [rax + rcx], 0
		inc rcx
		jmp .loop

	.ret_ok:
		pop r12
		ret

	.ret_overflow:
		call __errno_location wrt ..plt
		mov WORD [rax], 12 ;; ENOMEN
		mov rax, 0
		pop r12
		ret







        ;; register cheat-sheet https://gist.github.com/justinian/385c70347db8aca7ba93e87db90fc9a6  

	;;  parameter order:  RDI, RSI, RDX, RCX, R8, R9,



	;;  instruction list https://www.nasm.us/doc/nasmaf.html

	;;  saved registers: rbx, rsp, rbp, r12-r15 (if changed must be restored before return)

	;;  syscall list https://github.com/las-nish/NASM-Assembly-Collection/blob/main/Linux%20System%20Call.MD
;; %rax | System call | %rdi            | %rsi            | %rdx
;; 0	| sys_read    | unsigned int fd | char *buf       | size_t count
;; 1	| sys_write   | unsigned int fd | const char *buf | size_t count

section .note.GNU-stack noalloc noexec nowrite progbits
