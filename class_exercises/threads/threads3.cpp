#include<iostream>
#include<thread>
#include <chrono>

typedef unsigned long long ull;
using namespace std;

//Global Var
ull totalEvenNum = 0;
ull totoalOddNum = 0;

void SumEven(ull Number) {
    ;
    for (ull i = 1; i <= Number; i++) {
        if ((i % 2) == 0)
            totalEvenNum += i;
    }
}

void SumOdd(ull Number) {
    for (ull i = 1; i <= Number; i++) {
        if ((i % 2) == 1) {
            totoalOddNum += i;
        }
    }
}

int main() {
    ull inputNum = 3546546666;
    auto start = chrono::steady_clock::now();
    thread t1(SumEven, inputNum);
    thread t2(SumOdd, inputNum);

    t1.join();
    t2.join();
    auto finish = chrono::steady_clock::now();
    chrono::duration<double> elapsed = finish - start;
    cout << "Sum of Even: "
              << totalEvenNum << "  Sum of Odd: "
              << totoalOddNum << std::endl;
    cout << "Time Elasped = "<< elapsed.count()<<
        std::endl;
    return 0;
}