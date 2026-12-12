#include <iostream>
#include <array>
#include <vector>

using namespace std;

int main()
{
  // array<array<int, 5>, 2> numbers{{{1, 2, 3, 53, 2}, {4, 3, 5, 78, 6}}};

  // for (auto cols : numbers)
  // {
  //   for (auto row : cols)
  //   {
  //     cout << row << endl;
  //   }
  // }

  vector<int> newNumbers{45, 66, 4, 34, 56};

  for (auto i = newNumbers.begin(); i != newNumbers.end(); i++)
  {
    cout << i << endl;
  }

  return 0;
}