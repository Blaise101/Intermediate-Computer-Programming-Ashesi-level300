#include <iostream>
#include <iomanip>
using namespace std;

const double rate = 0.015;
int main()
{
  double creditCardBalance, payment, remaining;
  double penalty = 0.00;
  cout << "Enter account balance: ";
  cin >> creditCardBalance;
  cout << "Enter payment amount: ";
  cin >> payment;
  remaining = creditCardBalance - payment;
  if (remaining > 0)
  {
    penalty = remaining * 0.015;
    remaining -= penalty;
  }
  cout << "Penalty =  " << penalty << setprecision(2) << " GHs" << endl;
  cout << "Remaining Balance =  " << remaining << setprecision(2) << " GHs" << endl;
  return 0;
}