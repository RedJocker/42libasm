#include <stdio.h>

extern int add_one(int n);
extern int add(int x, int y);
extern int ft_strlen(char *str);
extern char *ft_strcpy(char *des, char *src);
extern int ft_strcmp(const char *s1, const char *s2);

int main(void)
{

	char *v = "";
	char dest[10] = {0};


	ft_strcpy(dest, v);

	printf("result: %s\n", dest);
	
	int a = 33;
	int ret = add(a, 40);

	printf("a\n");
	printf("%d\n", ft_strlen(v));
	printf("b\n");
	printf("ft_strcmp %d\n", ft_strcmp(v, "a"));
	return 0;
}
