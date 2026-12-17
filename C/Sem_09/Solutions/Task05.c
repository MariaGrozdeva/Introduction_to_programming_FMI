#include <stdio.h>
#include <stdlib.h>

int isPrime(int num)
{
    if (num < 2)
    {
        return 0;
    }
    for (int i = 2; i <= num / i; i++)
    {
        if (num % i == 0)
        {
            return 0;
        }
    }
    return 1;
}

size_t getPrimesCount(const int* arr, size_t size)
{
    size_t primesCount = 0;
    for (size_t i = 0; i < size; i++)
    {
        if (isPrime(arr[i]))
        {
            primesCount++;
        }
    }
    return primesCount;
}

void filterPrimes(int** arr, size_t* size)
{
    size_t newSize = getPrimesCount(*arr, *size);
    if (newSize == 0)
    {
        free(*arr);
        *arr = NULL;
        *size = 0;
        return;
    }

    int* temp = (int*)malloc(newSize * sizeof(int));
    if (!temp)
    {
        perror("Failed to allocate memory");
        return;
    }

    unsigned int tempIter = 0;
    for (size_t i = 0; i < *size; i++)
    {
        if (isPrime((*arr)[i]))
        {
            temp[tempIter++] = (*arr)[i];
        }
    }

    free(*arr);
    *arr = temp;
    *size = newSize;
}

int main()
{
    size_t n = 0;
    printf("Enter array size:\n");
    scanf("%zu", &n);

    int* arr = (int*)malloc(n * sizeof(int));
    if (!arr)
    {
        perror("Failed to allocate memory");
        return 1;
    }

    printf("Enter array:\n");
    for (size_t i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    filterPrimes(&arr, &n);

    printf("Prime numbers:\n");
    for (size_t i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}
