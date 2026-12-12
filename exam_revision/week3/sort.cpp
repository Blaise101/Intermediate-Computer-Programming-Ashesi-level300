#include <iostream>
#include <array>
#include <algorithm>
using namespace std;

int main()
{
  array<int, 5> numbers{40, 10, 50, 20, 30};

  sort(numbers.begin(), numbers.end());

  for (int value : numbers)
  {
    cout << value << " ";
  }

  return 0;
}