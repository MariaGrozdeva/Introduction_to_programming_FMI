#include <stdio.h>
#include <string.h>

#define MAX_SIZE 64

int isValidWordSymbol(const char symbol)
{
	return (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z') || (symbol >= '0' && symbol <= '9') || symbol == '_';
}

char toLowerCase(const char symbol)
{
	if (symbol >= 'A' && symbol <= 'Z')
	{
		return symbol + ('a' - 'A');
	}
	return symbol;
}

size_t getWordLength(const char* word)
{
	size_t len = 0;
	while (isValidWordSymbol(word[len]))
	{
		len++;
	}
	return len;
}

const char* skipToNextWord(const char* str)
{
	while (*str != '\0' && !isValidWordSymbol(*str))
	{
		str++;
	}
	return str;
}

int areWordsEqualIgnoreCase(const char* first, const char* second, const size_t len)
{
	for (size_t i = 0; i < len; i++)
	{
		if (toLowerCase(first[i]) != toLowerCase(second[i]))
		{
			return 0;
		}
	}
	return 1;
}

// Counts the occurrences of word (with length wordLen) in str, case-insensitive.
unsigned int countOccurrences(const char* str, const char* word, const size_t wordLen)
{
	unsigned int count = 0;
	str = skipToNextWord(str);

	while (*str != '\0')
	{
		size_t currentLen = getWordLength(str);
		if (currentLen == wordLen && areWordsEqualIgnoreCase(str, word, wordLen))
		{
			count++;
		}
		str = skipToNextWord(str + currentLen);
	}

	return count;
}

void getMostFrequentWord(const char* str, char* resultStr)
{
	if (str == NULL || resultStr == NULL)
	{
		return;
	}

	const char* bestWord = NULL;
	size_t bestLen = 0;
	unsigned int bestCount = 0;

	const char* current = skipToNextWord(str);
	while (*current != '\0')
	{
		size_t currentLen = getWordLength(current);

		// It is enough to count from the current word onwards:
		// the first occurrence of a word always gets its full count.
		unsigned int count = countOccurrences(current, current, currentLen);
		if (count > bestCount)
		{
			bestCount = count;
			bestWord = current;
			bestLen = currentLen;
		}

		current = skipToNextWord(current + currentLen);
	}

	for (size_t i = 0; i < bestLen; i++)
	{
		resultStr[i] = toLowerCase(bestWord[i]);
	}
	resultStr[bestLen] = '\0';
}

int main()
{
	char str[MAX_SIZE];
	fgets(str, MAX_SIZE, stdin);
	str[strcspn(str, "\n")] = '\0'; // Remove newline

	char resultStr[MAX_SIZE];

	getMostFrequentWord(str, resultStr);
	fputs(resultStr, stdout);
}
