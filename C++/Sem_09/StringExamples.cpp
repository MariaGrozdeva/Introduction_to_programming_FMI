#include <iostream>
using namespace std;

size_t myStrlen(const char* str)
{
	if (str == nullptr)
	{
		return 0;
	}

	size_t count = 0;
	while (*str != '\0')
	{
		count++;
		str++;
	}
	return count;
}

// we assume that dest has enough space
char* myStrcpy(char* dest, const char* src)
{
	if (dest == nullptr || src == nullptr)
	{
		return dest;
	}

	char* start = dest;
	while (*src != '\0')
	{
		*dest = *src;
		dest++;
		src++;
	}
	*dest = '\0';
	return start;
}

// we assume that dest has enough space
char* myStrcat(char* dest, const char* src)
{
	char* start = dest;
	size_t destLen = myStrlen(dest);
	dest += destLen;
	myStrcpy(dest, src);
	return start;
}

// - lhs < rhs
// 0 lhs == rhs
// + lhs > rhs
int myStrcmp(const char* lhs, const char* rhs)
{
	if (lhs == nullptr || rhs == nullptr)
	{
		return 0; // some error value
	}

	while (*lhs && (*lhs == *rhs))
	{
		lhs++;
		rhs++;
	}

	return (unsigned char)*lhs - (unsigned char)*rhs;
}

bool isDigit(char ch)
{
	return ch >= '0' && ch <= '9';
}
int myAtoi(const char* str)
{
	if (str == nullptr)
	{
		return 0; // some error value
	}

	while (*str == ' ' || *str == '\t' || *str == '\n')
	{
		str++;
	}

	bool negative = false;
	if (*str == '-')
	{
		str++;
		negative = true;
	}

	int result = 0;
	while (isDigit(*str))
	{
		unsigned short digit = *str - '0';
		(result *= 10) += digit;
		str++;
	}

	return negative ? -result : result;
}

int main()
{
	cout << myAtoi("57452");
}

