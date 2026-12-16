#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

extern int add_one(int n);
extern int add(int x, int y);
extern int ft_strlen(char *str);
extern char *ft_strcpy(char *des, char *src);
extern int ft_strcmp(const char *s1, const char *s2);
extern ssize_t ft_read(int fd, void *buf, size_t count); 
extern ssize_t ft_write(int fd, const void *buf, size_t count);
extern char *ft_strdup(const char *s);
extern void *ft_calloc(size_t nmemb, size_t size);


int main(void)
{

	char *v = "fsadfd";
	char dest[10] = {0};

	ft_strcpy(dest, v);

	printf("result: %s\n", dest);

	int a = 33;
	int ret = add(a, 40);

	printf("a\n");
	printf("len('%s') = %d\n",v, ft_strlen(v));
	printf("b\n");
	printf("ft_strcmp %d\n", ft_strcmp(v, "a"));

	char dest2[10] = {0};
	const int stdin = 10;
	int fd = open("./abc", O_WRONLY, 0666);
	close(fd);
	printf("fd: %d\n", fd);
	ssize_t ret2 = ft_read(-1, (void *) 99999999999, 10);
	int errn = errno;
	printf("ret2: %ld, dest2: %s\n", ret2, dest2);
	printf("errn: %d\n", errn);
	ft_write(1, "hello\n", sizeof("hello\n") - 1);
	ssize_t ret3 = ft_write(10, "hello\n", sizeof("hello\n") - 1);
	errn = errno;
	printf("errn: %d\n", errn);

	return 0;
}
