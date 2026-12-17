#include <iostream>
using namespace std;

bool isPrime(int num)
{
	if (num < 2)
	{
		return false;
	}
	for (int i = 2; i <= num / i; i++)
	{
		if (num % i == 0)
		{
			return false;
		}
	}
	return true;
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

void filterPrimes(int*& arr, size_t& size)
{
	size_t newSize = getPrimesCount(arr, size);
	int* temp = new int[newSize];

	unsigned int tempIter = 0;
	for (size_t i = 0; i < size; i++)
	{
		if (isPrime(arr[i]))
		{
			temp[tempIter++] = arr[i];
		}
	}

	delete[] arr;
	arr = temp;
	size = newSize;
}

int main()
{
	size_t n;
	cout << "Enter array size:" << endl;
	cin >> n;

	int* arr = new int[n];
	cout << "Enter array:" << endl;
	for (size_t i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	filterPrimes(arr, n);

	for (size_t i = 0; i < n; i++)
	{
		cout << arr[i] << ' ';
	}

	delete[] arr; // !!!!!
}
