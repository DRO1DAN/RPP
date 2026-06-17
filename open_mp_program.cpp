#include <iostream>
#include <cmath>
#include <chrono>
#include <omp.h>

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
    int start = 1, end = 100000000;
    int numThreads;

    cout << "Enter number of threads: ";
    cin >> numThreads;

    omp_set_num_threads(numThreads);

    int primeCount = 0;
    auto begin = chrono::high_resolution_clock::now();

#pragma omp parallel for reduction(+:primeCount) schedule(dynamic)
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
