#include <stdio.h>
#include <string.h>

#define MAX_TEXT_SIZE 1024
#define MAX_WORD_SIZE 32

int isPrefix(const char* pattern, const char* str)
{
	while (*pattern != '\0' && *str != '\0')
	{
		if (*pattern != *str)
		{
			return 0;
		}
		pattern++;
		str++;
	}

	return *pattern == '\0';
}

// Shifts the text after the first oldWordLen symbols so that exactly newWordLen symbols are left for the new word.
void resize(char* text, const size_t oldWordLen, const size_t newWordLen)
{
	size_t textLen = strlen(text);

	if (newWordLen < oldWordLen)
	{
		size_t diff = oldWordLen - newWordLen;
		for (size_t i = newWordLen; i <= textLen - diff; i++) // Also moves the '\0'
		{
			text[i] = text[i + diff];
		}
	}
	else if (newWordLen > oldWordLen)
	{
		size_t diff = newWordLen - oldWordLen;
		for (size_t i = textLen + diff; i >= newWordLen; i--) // Also moves the '\0'
		{
			text[i] = text[i - diff];
		}
	}
}

void replaceSingleWordInBeginning(char* text, const char* newWord, const size_t newWordLen)
{
	for (size_t i = 0; i < newWordLen; i++)
	{
		text[i] = newWord[i];
	}
}

// We suppose that there is enough space in text.
void replace(char* text, const char* wordToBeReplaced, const char* newWord)
{
	if (text == NULL || wordToBeReplaced == NULL || newWord == NULL || *wordToBeReplaced == '\0')
	{
		return;
	}

	char* textIter = text;

	size_t wordToBeReplacedLen = strlen(wordToBeReplaced);
	size_t newWordLen = strlen(newWord);

	while (*textIter != '\0')
	{
		if (isPrefix(wordToBeReplaced, textIter))
		{
			resize(textIter, wordToBeReplacedLen, newWordLen);
			replaceSingleWordInBeginning(textIter, newWord, newWordLen);
			textIter += newWordLen; // Skip the new word, so it is not checked again
		}
		else
		{
			textIter++;
		}
	}
}

int main()
{
	char text[MAX_TEXT_SIZE];
	fgets(text, MAX_TEXT_SIZE, stdin);
	text[strcspn(text, "\n")] = '\0'; // Remove newline

	char wordToBeReplaced[MAX_WORD_SIZE];
	char newWord[MAX_WORD_SIZE];
	scanf("%31s", wordToBeReplaced); // Reads until a space
	scanf("%31s", newWord);

	replace(text, wordToBeReplaced, newWord);
	fputs(text, stdout);
}
