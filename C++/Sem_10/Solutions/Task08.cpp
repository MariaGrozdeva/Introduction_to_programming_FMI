#include <iostream>
#include <cstring>
using namespace std;

#pragma warning (disable : 4996)

bool isDigit(char ch)
{
	return ch >= '0' && ch <= '9';
}

const char* getDigitName(char digit)
{
	static const char* DIGIT_NAMES[] = { "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine" };
	return DIGIT_NAMES[digit - '0'];
}

size_t getResultLength(const char* str)
{
	size_t length = 0;
	while (*str != '\0')
	{
		if (isDigit(*str))
		{
			length += strlen(getDigitName(*str));
		}
		else
		{
			length++;
		}
		str++;
	}
	return length;
}

char* replaceDigitsWithNames(const char* str)
{
	if (!str)
	{
		return nullptr;
	}

	char* result = new char[getResultLength(str) + 1];
	unsigned int resultIter = 0;

	while (*str != '\0')
	{
		if (isDigit(*str))
		{
			const char* digitName = getDigitName(*str);
			strcpy(result + resultIter, digitName);
			resultIter += strlen(digitName);
		}
		else
		{
			result[resultIter++] = *str;
		}
		str++;
	}

	result[resultIter] = '\0';
	return result;
}

int main()
{
	constexpr size_t MAX_SIZE = 1024;
	char str[MAX_SIZE + 1];
	cin.getline(str, MAX_SIZE);

	char* result = replaceDigitsWithNames(str);
	cout << result;

	delete[] result;
}
