#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int isDigit(char ch)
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
        return NULL;
    }

    char* result = (char*)malloc((getResultLength(str) + 1) * sizeof(char));
    if (!result)
    {
        perror("Failed to allocate memory");
        return NULL;
    }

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
    char str[MAX_SIZE + 1];
    printf("Enter a string: \n");
    if (!fgets(str, MAX_SIZE, stdin))
    {
        perror("Failed to read input");
        return 1;
    }

    // Remove trailing newline character from fgets
    str[strcspn(str, "\n")] = '\0';

    char* result = replaceDigitsWithNames(str);
    if (result)
    {
        printf("%s\n", result);
        free(result);
    }
    return 0;
}
