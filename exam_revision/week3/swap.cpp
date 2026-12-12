#include <iostream>

using namespace std;

void swapbyReference(int &a, int &b)
{
  int c = b;
  b = a;
  a = c;
}

int main()
{
  int num1, num2;
  cout << "First Number: ";
  cin >> num1;
  cout << "Second Number: ";
  cin >> num2;

  cout << "Before swap. \n";
  cout << "First Number: " << num1 << ", Second Number: " << num2 << endl;

  swapbyReference(num1, num2);

  cout << "After swap. \n";
  cout << "First Number: " << num1 << ", Second Number: " << num2 << endl;
  ;
}
