#include <iostream>
#include <vector>

using namespace std;

int main()
{

  vector<vector<int>> m = {
      {2, 4, 6},
      {1, 3, 5},
      {7, 8, 9}};

  vector<int> sums{};

  for (size_t row = 0; row < m.size(); row++)
  {
    for (size_t col = 0; col < m[row].size(); col++)
    {
      sums.at(row) += m[row][col];
    }
  }

  for (auto sum : sums)
  {
    cout << sum << ", ";
  }

  return 0;
}