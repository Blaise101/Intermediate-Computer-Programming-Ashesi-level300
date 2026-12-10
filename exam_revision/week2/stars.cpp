#include <iostream>
#include <iomanip>

using namespace std;

void first()
{
  for (int i = 0; i <= 9; i++)
  {
    for (int j = 0; j <= i; j++)
    {
      cout << setw(1) << "*";
    }
    cout << endl;
  }
  for (int i = 0; i <= 8; i++)
  {
    for (int j = 8; j >= i; j--)
    {
      cout << setw(1) << "*";
    }
    cout << endl;
  }
}

void second()
{
  for (int i = 0; i <= 9; i++)
  {
    for (int j = 9; j > i; j--)
    {
      cout << setw(1) << " ";
    }
    for (int k = 0; k <= i; k++)
    {
      cout << setw(1) << "*";
    }
    cout << endl;
  }

  for (int i = 0; i <= 8; i++)
  {
    for (int j = 8; j >= i; j--)
    {
      cout << setw(1) << "*";
    }
    cout << endl;
  }
}

void third()
{
  for (int i = 0; i <= 9; i++)
  {
    for (int j = 9; j > i; j--)
    {
      cout << " ";
    }
    for (int k = 0; k <= i; k++)
    {
      cout << "*";
    }
    for (int k = 0; k <= i - 1; k++)
    {
      cout << "*";
    }
    cout << endl;
  }
  for (int i = 0; i <= 8; i++)
  {
    for (int j = 0; j <= i; j++)
    {
      cout << " ";
    }
    for (int k = 8; k >= i; k--)
    {
      cout << "*";
    }
    for (int k = 8; k >= i + 1; k--)
    {
      cout << "*";
    }
    cout << endl;
  }
}

int main()
{
  first();
  second();
  third();
  return 0;
}