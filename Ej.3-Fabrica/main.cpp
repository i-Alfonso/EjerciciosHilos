//
// Created by Alfonso Perez Garcia.
//
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

int caja1 = 0, caja2 = 0, caja3 = 0;
bool listo1 = false, listo2 = false, listo3 = false;
mutex mtx;
condition_variable cv;

void persona1()
{
    for (int i = 0; i < 50; ++i)
    {
        this_thread::sleep_for(chrono::milliseconds(20));
        mtx.lock();
        caja1++;
        mtx.unlock();
    }
    mtx.lock();
    listo1 = true;
    cv.notify_one();
    mtx.unlock();
}

void persona2()
{
    for (int i = 0; i < 100; ++i)
    {
        this_thread::sleep_for(chrono::milliseconds(20));
        mtx.lock();
        caja2++;
        mtx.unlock();
    }
    mtx.lock();
    listo2 = true;
    cv.notify_one();
    mtx.unlock();
}

void persona3()
{
    for (int i = 0; i < 200; ++i)
    {
        this_thread::sleep_for(chrono::milliseconds(20));
        mtx.lock();
        caja3++;
        mtx.unlock();
    }
    mtx.lock();
    listo3 = true;
    cv.notify_one();
    mtx.unlock();
}

void contador()
{
    unique_lock<mutex> lock(mtx);

    cv.wait(lock, []
            { return listo1 && listo2 && listo3; });
    int total = caja1 + caja2 + caja3;
    cout << "Conteo final de hojas: " << total << endl;
    cout << "Caja 1: " << caja1 << ", Caja 2: " << caja2 << ", Caja 3: " << caja3 << endl;
}

// void contador()
// {
//     mtx.lock();
//     while (!(listo1 && listo2 && listo3)) {
//         mtx.unlock();
//         this_thread::sleep_for(chrono::milliseconds(10));
//         mtx.lock();
//     }
//     int total = caja1 + caja2 + caja3;
//     cout << "Conteo final de hojas: " << total << endl;
//     cout << "Caja 1: " << caja1 << ", Caja 2: " << caja2 << ", Caja 3: " << caja3 << endl;
//     mtx.unlock();
// }

int main()
{
    thread t1(persona1);
    thread t2(persona2);
    thread t3(persona3);
    thread t4(contador);

    t1.join();
    t2.join();
    t3.join();
    t4.join();

    return 0;
}
