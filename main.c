#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

extern int ft_strlen(char *str);
extern char *ft_strcpy(char *des, char *src);
extern int ft_strcmp(const char *s1, const char *s2);
extern ssize_t ft_read(int fd, void *buf, size_t count);
extern ssize_t ft_write(int fd, const void *buf, size_t count);
extern char *ft_strdup(const char *s);
extern void *ft_calloc(size_t nmemb, size_t size);

int assert_notsame(void *ptr1, void *ptr2, char *out_message)
{
	if (ptr1 != ptr2) {
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected pointer to not be the same pointer");
	return 0;
}


int assert_same(void *ptr1, void *ptr2, char *out_message)
{
	if (ptr1 == ptr2) {
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected: <%p>, Actual: <%p>\n", ptr1, ptr2);
	return 0;
}


int assert_intequals(int expected, int actual, char *out_message)
{
	if (expected == actual) {
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected: <%d>, Actual: <%d>", expected, actual);
	return 0;
}


int assert_longequals(ssize_t expected, ssize_t actual, char *out_message)
{
	if (expected == actual) {
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected: <%ld>, Actual: <%ld>", expected, actual);
	return 0;
}


int assert_zero_array(char *buffer, size_t size, char *out_message)
{

	for (size_t i = 0; i < size; ++i)
	{
		int ret = assert_intequals(0, (int) buffer[i], out_message);
		if(!ret)
		{
			sprintf(out_message,
					"[FAIL]\nExpected zero array of size %zu, was not zeroed", size);
			return ret;
		}
	}
	strcpy(out_message, "[OK]");
	return 0;
}


int assert_strequals(char *expected, char *actual, char *out_message)
{
	if (strcmp(expected, actual) == 0) {
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected: <%s>, Actual: <%s>", expected, actual);
	return 0;
}


int assert_strnequals(
	char *expected, char *actual, size_t size, char *out_message)
{
	if (strncmp(expected, actual, size) == 0)
	{
		strcpy(out_message, "[OK]");
		return 1;
	}
	sprintf(out_message, "[FAIL]\n\tExpected: <%s>, Actual: <%s>", expected, actual);
	return 0;
}

void case_test_of_ft_strlen(char *tested, int expected)
{

	char result_message[100] = {0};

	int actual = ft_strlen(tested);
	assert_intequals(expected, actual, result_message);
	printf("ft_strlen('%s') == %d ? %s\n", tested, expected, result_message);
}

void case_test_of_ft_strcpy(char *tested)
{

	char actual[100] = {0};
	char result_message[100] = {0};

	ft_strcpy(actual, tested);
	assert_strequals(tested, actual, result_message);
	printf("ft_strcpy('%s') == %s ? %s\n", tested, tested, result_message);
}

void case_test_of_ft_strcmp(char *tested0, char *tested1)
{

	char result_message[100] = {0};
	int expected = strcmp(tested0, tested1);
	int expected_norm = expected == 0 ? 0 : expected / abs(expected);

	int actual = ft_strcmp(tested0, tested1);
	int actual_norm = actual == 0 ? 0 : actual / abs(actual);

	assert_intequals(expected_norm, actual_norm, result_message);
	char *expected_strrep;
	switch (expected_norm)
	{
		case 0:
		{
			expected_strrep = "== 0";
			break;
		}
		case 1:
		{
			expected_strrep = "> 0";
			break;
		}
		case -1:
		{
			expected_strrep = "< 0";
			break;
		}
		default:
		{
			expected_strrep = "UNEXPECTED EXPECTATION ON STRCMP";
		}

	}
	printf("ft_strcmp('%s', '%s') %s ? %s\n", tested0, tested1, expected_strrep, result_message);
}

void case_test_of_ft_read(
	int fd,
	char *out_buffer,
	size_t size_read,
	char *expect_content,
	ssize_t expect_return,
	int expect_error
)
{
	char result_message[100] = {0};
	ssize_t actual_return;
	int actual_error;

	actual_return = ft_read(fd, out_buffer, size_read);
	actual_error = errno;

	assert_longequals(expect_return, actual_return, result_message);

	printf("ft_read(%d, %p, %ld) == %ld ? %s\n",
		   fd, out_buffer, size_read, expect_return, result_message);


	if (expect_return >= 0)
	{
		assert_strequals(
			expect_content, out_buffer, result_message);
		printf("expect content = %s ? %s\n", expect_content, result_message);
	}
	else
	{
		assert_intequals(expect_error, actual_error, result_message);
		printf("expect errno = %d ? %s\n", expect_error, result_message);
	}


}

void case_test_of_ft_write(
	int fd,
	char *to_write,
	size_t to_write_size,
	ssize_t expect_return,
	int expect_error,
	int is_safe_to_read_to_write_buffer
) {
	if (expect_return >= 0 && !is_safe_to_read_to_write_buffer)
	{
		return (void) printf(
			"[ATTENTION] Invalid case_test_of_ft_write expect_return %ld "
			"is_safe_to_read_to_write_buffer %d",
			expect_return, is_safe_to_read_to_write_buffer
		);
	}
	char result_message[100] = {0};
	int actual_error;

	ssize_t actual_return = ft_write(fd, to_write, to_write_size);
	actual_error = errno;

	assert_intequals(expect_return, actual_return, result_message);
	if (!is_safe_to_read_to_write_buffer)
	{
		printf("ft_write(%d, unsafe_read_buffer, %zu) == %ld ? %s\n",
		   fd, to_write_size, expect_return, result_message);

	}
	else
	{
		printf("ft_write(%d, '%s', %zu) == %ld ? %s\n",
		   fd, to_write, to_write_size, expect_return, result_message);
	}

	if (expect_return >= 0)
	{
		char actual_content[100] = {0};
		char expect_content[100] = {0};

		lseek(fd, 0, SEEK_SET);
		strncpy(expect_content, to_write, to_write_size);
		read(fd, actual_content, to_write_size);
		assert_strequals(
			expect_content, actual_content, result_message);
		printf("expect content = %s ? %s\n", expect_content, result_message);
	}
	else
	{
		assert_intequals(expect_error, actual_error, result_message);
		printf("expect errno = %d ? %s\n", expect_error, result_message);
	}
}

void case_test_of_ft_strdup(char* tested)
{
	char result_message[100] = {0};
	char *ret = ft_strdup(tested);

	assert_strequals(ret, tested, result_message);

	printf("ft_strdup('%s') = '%s' ? %s\n", ret, ret, result_message);
	assert_notsame(ret, tested, result_message);
	printf("%p != %p ? %s", tested, ret, result_message);
	free(ret);

}

void case_test_of_ft_calloc(size_t size, size_t num_elements, int overflows)
{
	char result_message[100] = {0};
	void * ret;
	int errn;

	ret = ft_calloc(size, num_elements);
	errn = errno;
	if (!overflows)
	{
		assert_zero_array((char *) ret, size * num_elements, result_message);
	}
	else
	{
		assert_same(0, ret, result_message);
	}
	free(ret);

	printf("ft_calloc(%zu, %zu) = %p ? %s\n", size, num_elements, ret, result_message);

}


void test_ft_strlen(void)
{
	printf("\n** TEST_FT_STRLEN **\n");

	case_test_of_ft_strlen("", 0);
	case_test_of_ft_strlen("\0", 0);
	case_test_of_ft_strlen("\0dasjfkfdjslak", 0);
	case_test_of_ft_strlen("a", 1);
	case_test_of_ft_strlen("A", 1);
	case_test_of_ft_strlen("0", 1);
	case_test_of_ft_strlen("\n", 1);
	case_test_of_ft_strlen("\t", 1);
	case_test_of_ft_strlen(" ", 1);
	case_test_of_ft_strlen("\v", 1);
	case_test_of_ft_strlen("\f", 1);
	case_test_of_ft_strlen(";", 1);
	case_test_of_ft_strlen("@", 1);
	case_test_of_ft_strlen("\r", 1);
	case_test_of_ft_strlen("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVXWYZ0123456789!@#$%*()_-+=[´`^}]~<,>.:;\\|", 90);

	return (void) printf("\n");
}

void test_ft_strcpy(void)
{
	printf("** TEST_FT_STRCPY **");

	case_test_of_ft_strcpy("");
	case_test_of_ft_strcpy("\0");
	case_test_of_ft_strcpy("\0dasjfkfdjslak");
	case_test_of_ft_strcpy("a");
	case_test_of_ft_strcpy("A");
	case_test_of_ft_strcpy("0");
	case_test_of_ft_strcpy("\n");
	case_test_of_ft_strcpy("\t");
	case_test_of_ft_strcpy(" ");
	case_test_of_ft_strcpy("\v");
	case_test_of_ft_strcpy("\f");
	case_test_of_ft_strcpy(";");
	case_test_of_ft_strcpy("@");
	case_test_of_ft_strcpy("\r");
	case_test_of_ft_strcpy("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVXWYZ0123456789!@#()_-+=[´`^}]~<,>.:;\\|");


	return (void) printf("\n");
}

void test_ft_strcmp(void)
{
	printf("\n** TEST_FT_STRCMP **\n");

	case_test_of_ft_strcmp("", "");
	case_test_of_ft_strcmp("\0", "");
	case_test_of_ft_strcmp("\0dasjfkfdjslak", "");
	case_test_of_ft_strcmp("", " ");
	case_test_of_ft_strcmp("\0", "\\");
	case_test_of_ft_strcmp("\0dasjfkfdjslak", "a");
	case_test_of_ft_strcmp("a", "A");
	case_test_of_ft_strcmp("a", "a");
	case_test_of_ft_strcmp("A", "a");
	case_test_of_ft_strcmp("A", "A");
	case_test_of_ft_strcmp("0", "0");
	case_test_of_ft_strcmp("0", " ");
	case_test_of_ft_strcmp("0", "O");
	case_test_of_ft_strcmp("0", "\0");
	case_test_of_ft_strcmp("\n", "\n");
	case_test_of_ft_strcmp("\n", "\t");
	case_test_of_ft_strcmp("\n", "\0");
	case_test_of_ft_strcmp("\t", "\n");
	case_test_of_ft_strcmp("\t", "\0");
	case_test_of_ft_strcmp("\t", " ");
	case_test_of_ft_strcmp(" ", "\n");
	case_test_of_ft_strcmp(" ", "\t");
	case_test_of_ft_strcmp(" ", " ");
	case_test_of_ft_strcmp("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVXWYZ0123456789!@#()_-+=[´`^}]~<,>.:;\\|", "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVXWYZ0123456789!@#()_-+=[´`^}]~<,>.:;\\|");

	return (void) printf("\n");
}

void test_ft_read(void)
{
	printf("\n** TEST_FT_READ **\n");

	char *test_file = "./test_file.txt";
	int fd;
	char out_buffer[100] = {0};

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	write(fd, "hello", sizeof("hello"));
	lseek(fd, 0, SEEK_SET);
	case_test_of_ft_read(fd, out_buffer, 1, "h", 1, 0);
	remove(test_file);

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	write(fd, "hello", sizeof("hello"));
	lseek(fd, 0, SEEK_SET);
	case_test_of_ft_read(fd, out_buffer, sizeof("hello"), "hello", 6, 0);
	remove(test_file);

	/* fd = open(test_file, O_RDWR|O_CREAT, 0666); */
	/* write(fd, "hello", sizeof("hello")); */
	/* lseek(fd, 0, SEEK_SET); */
	/* case_test_of_ft_read(fd, 0, sizeof("hello"), "hello", -1, 14); */
	/* remove(test_file); */

	/* case_test_of_ft_read(10, 0, 1, "invalid_fd", -1, 9); */
	/* remove(test_file); */

	return (void) printf("\n");
}

void test_ft_write(void)
{
	printf("\n** TEST_FT_WRITE **\n");

	char *test_file = "./test_file.txt";
	int fd;

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	case_test_of_ft_write(fd, "hello", 1, 1, 0, 1);
	close(fd);
	remove(test_file);

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	case_test_of_ft_write(fd, "hello", 2, 2, 0, 1);
	close(fd);
	remove(test_file);

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	case_test_of_ft_write(fd, "hello", 5, 5, 0, 1);
	close(fd);
	remove(test_file);

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	case_test_of_ft_write(fd, "hello", 0, 0, 0, 1);
	close(fd);
	remove(test_file);

	fd = open(test_file, O_RDWR|O_CREAT, 0666);
	case_test_of_ft_write(fd, "", 1, 1, 0, 1);
	close(fd);
	remove(test_file);


	case_test_of_ft_write(10, "error fd invalid", 3, -1, 9, 1);
	// case_test_of_ft_write(1, (char *) 9999999999, 3, -1, 14, 0);


	return (void) printf("\n");;
}

void test_ft_strdup(void)
{
	printf("\n** TEST_FT_STRDUP **\n");

	case_test_of_ft_strdup("hello");
	case_test_of_ft_strdup("");
	case_test_of_ft_strdup("\n\t");



	return (void) printf("\n");;
}

void test_ft_calloc(void)
{
	printf("\n** TEST_FT_CALLOC **\n");

	case_test_of_ft_calloc(10, 10, 0);
	case_test_of_ft_calloc(0, 10, 0);
	case_test_of_ft_calloc(10, 0, 0);
	case_test_of_ft_calloc(999999999999, 99999999999, 1);

	return (void) printf("\n");;
}



int main(void)
{

	test_ft_strlen();
	test_ft_strcpy();
	test_ft_strcmp();
	test_ft_write();
	test_ft_read();
	test_ft_strdup();
	test_ft_calloc();
	return 0;
}
