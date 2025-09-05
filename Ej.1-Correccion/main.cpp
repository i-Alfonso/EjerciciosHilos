#include <iostream>
#include <thread>

using namespace std;

int x;

void P1()
{
    x = x + 10;
}

void P2()
{
    if (x > 100)
        cout << x << endl;
    else
        cout << (x - 50) << endl;
}

int main()
{
    x = 100;

    thread t1(P1);
    thread t2(P2);

    t1.join();
    t2.join();

    return 0;
}
