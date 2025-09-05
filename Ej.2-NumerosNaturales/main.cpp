//
// Created by Alfonso Perez Garcia.
//
#include <iostream>
#include <thread>
#include <vector>
#include <cmath>
#include <mutex>

using namespace std;

mutex mtx;

bool esPrimo(int n)
{
    if (n < 2)
        return false;
    for (int i = 2; i <= sqrt(n); ++i)
        if (n % i == 0)
            return false;
    return true;
}

void mostrarPares(vector<int> arr)
{
    lock_guard<mutex> lock(mtx);
    cout << "Pares: ";
    for (int n : arr)
        if (n % 2 == 0)
            cout << n << " ";
    cout << endl;
}

void mostrarNones(vector<int> arr)
{
    lock_guard<mutex> lock(mtx);
    cout << "Nones: ";
    for (int n : arr)
        if (n % 2 != 0)
            cout << n << " ";
    cout << endl;
}

void mostrarPrimos(vector<int> arr)
{
    lock_guard<mutex> lock(mtx);
    cout << "Primos: ";
    for (int n : arr)
        if (esPrimo(n))
            cout << n << " ";
    cout << endl;
}

int main()
{
    vector<int> arreglo(100);
    for (int i = 0; i < 100; ++i)
        arreglo[i] = i + 1;

    thread t1(mostrarPares, arreglo);
    thread t2(mostrarNones, arreglo);
    thread t3(mostrarPrimos, arreglo);

    t1.join();
    t2.join();
    t3.join();

    return 0;
}
