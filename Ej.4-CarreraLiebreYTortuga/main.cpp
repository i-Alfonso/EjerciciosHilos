//
// Created by Alfonso Perez Garcia.
//

#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>

using namespace std;

const int META = 100;
int pos_tortuga = 0;
int pos_liebre = 0;
mutex mtx;

void tortuga()
{
    int velocidad = 2;
    while (pos_tortuga < META)
    {
        this_thread::sleep_for(chrono::milliseconds(200));
        mtx.lock();
        pos_tortuga += velocidad;
        mtx.unlock();
    }
}

void liebre()
{
    int velocidad = 1;
    int tiempo = 0;
    while (pos_liebre < META)
    {
        this_thread::sleep_for(chrono::milliseconds(200));
        tiempo++;
        // La liebre acelera después de 10 ciclos
        if (tiempo == 10)
            velocidad = 3;
        mtx.lock();
        pos_liebre += velocidad;
        mtx.unlock();
    }
}

int main()
{

    cout << "=== Carrera liebre y tortuga ===" << endl;

    // Inicio de los hilos de la tortuga y la liebre
    thread t1(tortuga);
    thread t2(liebre);

    // Bucle principal para mostrar el progreso
    while (pos_tortuga < META && pos_liebre < META)
    {
        mtx.lock();
        cout << "Tortuga: " << pos_tortuga << " | Liebre: " << pos_liebre << endl;
        mtx.unlock();
        this_thread::sleep_for(chrono::milliseconds(200));
    }

    if (pos_liebre >= META && pos_tortuga >= META)
        cout << "¡Empate!" << endl;
    else if (pos_liebre >= META)
        cout << "¡La liebre gana!" << endl;
    else
        cout << "¡La tortuga gana!" << endl;

    t1.join();
    t2.join();

    return 0;
}
