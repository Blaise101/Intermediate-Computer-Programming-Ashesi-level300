#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

int main()
{
  vector<double> numbers = {};
  int count;
  double sum;
  cout << " Enter number of students: ";
  cin >> count;
  int i = 0;
  while (i < count)
  {
    double grade;
    cout << " Enter grades of student " << i + 1 << ": ";
    cin >> grade;
    if (grade < 0 || grade > 100)
    {
      cout << " Invalide grade. Provide grade between 0 and 100. " << endl;
      continue;
    }
    numbers.push_back(grade);
    sum += grade;
    i++;
  }

  cout << "The mean is: (";
  for (int j = 0; j < count; j++)
  {
    cout << numbers.at(j) << setprecision(2);
    if ((j + 1) < count)
    {
      cout << "+";
    }
  }
  cout << ")/" << count << " = " << sum / count << endl;

  return 0;
}