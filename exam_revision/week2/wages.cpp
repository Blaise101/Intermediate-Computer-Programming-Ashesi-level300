#include <iostream>
using namespace std;

int main()
{

  int num = 20;
  switch (num < 10)
  {
  case true:
    cout << "Yes!";
    break;
  default:
    cout << "No!";
    break;
  }
  return 0;
}