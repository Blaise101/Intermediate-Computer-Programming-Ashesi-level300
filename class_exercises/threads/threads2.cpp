#include <iostream>
#include <thread>
#include <time.h>
#include <chrono>

typedef unsigned long long ull;

// Global Var
ull totalEvenNum = 0;
ull totoalOddNum = 0;

void SumEven(ull Number)
{
  ;
  for (int i = 1; i <= Number; i++)
  {
    if ((i % 2) == 0)
      totalEvenNum += i;
  }
}

void SumOdd(ull Number)
{
  for (int i = 1; i <= Number; i++)
  {
    if ((i % 2) == 1)
    {
      totoalOddNum += i;
    }
  }
}

int main()
{
  ull inputNum = 3546546666;
  auto start = std::chrono::steady_clock::now();
  SumEven(inputNum);
  SumOdd(inputNum);
  auto finish = std::chrono::steady_clock::now();
  std::chrono::duration<double> elapsed = finish - start;
  std::cout << "Sum of Even: "
            << totalEvenNum << "  Sum of Odd: "
            << totoalOddNum << std::endl;
  std::cout << "Time Elasped = " << elapsed.count()
            << std::endl;

  return 0;
}