#include <iostream>
#include <cmath>
using namespace std;

// User-defined function to check if a number is prime
bool isPrime(int n)
{
  if (n <= 1)
    return false;

  if (n == 2)
    return true;

  if (n % 2 == 0)
    return false;

  for (int i = 3; i <= sqrt(n); i += 2)
  {
    if (n % i == 0)
      return false;
  }

  return true;
}

// User-defined function to calculate sum of primes
int sumPrimes(int start, int end)
{
  int sum = 0;

  for (int i = start; i <= end; i++)
  {
    if (isPrime(i))
      sum += i;
  }

  return sum;
}

int main()
{
  int num1, num2;

  cout << "Enter first positive integer (< 1,000,000,000): ";
  cin >> num1;

  cout << "Enter second positive integer (< 1,000,000,000): ";
  cin >> num2;

  // Ensure numbers are in increasing order
  if (num1 > num2)
    swap(num1, num2);

  int primeSum = sumPrimes(num1, num2);

  cout << "\nSum of all prime numbers between " << num1 << " and " << num2 << " = " << primeSum << endl;

  cout << "\nTwin Prime Pairs:\n";

  int previousPrime = -1;
  int twinCount = 0;

  for (int i = num1; i <= num2; i++)
  {
    if (isPrime(i))
    {
      if (previousPrime != -1 && (i - previousPrime == 2))
      {
        cout << "(" << previousPrime
             << ", " << i << ")" << endl;
        twinCount++;
      }

      previousPrime = i;
    }
  }

  cout << "\nNumber of twin prime pairs: " << twinCount << endl;

  return 0;
}