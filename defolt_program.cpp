#include <iostream>
#include <cmath>
#include <chrono>

using namespace std;

bool isPrime(int number) {
    if (number <= 1) return false;
    if (number == 2) return true;
    if (number % 2 == 0) return false;
    for (int i = 3; i <= sqrt(number); i += 2) {
        if (number % i == 0) return false;
    }
    return true;
}

int main() {
    int start = 1, end = 1e5;
    auto begin = chrono::high_resolution_clock::now();

    int primeCount = 0;
    for (int i = start; i <= end; ++i) {
        if (isPrime(i)) {
            ++primeCount;
        }
    }

    auto finish = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = finish - begin;

    cout << "Total prime numbers: " << primeCount << endl;
    cout << "Execution time: " << elapsed.count() << " seconds" << endl;
    return 0;
}