#include <iostream>
#include <thread>

using namespace std;

// Arreglo global
int a[9]; // Índices 0-8, usaremos 1-8

// Funciones del Nivel 1
void S1()
{
    a[3] = a[1] + 4;
    cout << "S1 ejecutado: a[3] = " << a[3] << endl;
}

void S2()
{
    a[4] = a[2] + 4;
    cout << "S2 ejecutado: a[4] = " << a[4] << endl;
}

// Funciones del Nivel 2
void S3(thread *h1)
{
    h1->join(); // Espera a S1
    a[5] = a[3] + 4;
    cout << "S3 ejecutado: a[5] = " << a[5] << endl;
}

void S4(thread *h2)
{
    h2->join(); // Espera a S2
    a[6] = a[4] + 4;
    cout << "S4 ejecutado: a[6] = " << a[6] << endl;
}

// Funciones del Nivel 3
void S5(thread *h3)
{
    h3->join(); // Espera a S3
    a[7] = a[5] + 4;
    cout << "S5 ejecutado: a[7] = " << a[7] << endl;
}

void S6(thread *h4)
{
    h4->join(); // Espera a S4
    a[8] = a[6] + 4;
    cout << "S6 ejecutado: a[8] = " << a[8] << endl;
}

void mostrarArreglo()
{
    cout << "Estado del arreglo: ";
    for (int i = 1; i <= 8; i++)
    {
        cout << "a[" << i << "]=" << a[i] << " ";
    }
    cout << endl;
}

int main()
{
    int opcion = 0;

    do
    {
        cout << "\n=== Menu ===\n";
        cout << "1. Ejecutar procesamiento paralelo por niveles\n";
        cout << "2. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
        {
            // Inicializar arreglo
            cout << "Ingrese valores iniciales:\n";
            cout << "a[1]: ";
            cin >> a[1];
            cout << "a[2]: ";
            cin >> a[2];

            // Inicializar el resto en 0
            for (int i = 3; i <= 8; i++)
            {
                a[i] = 0;
            }

            cout << "\nEstado inicial:" << endl;
            mostrarArreglo();

            cout << "\n=== Iniciando procesamiento ===\n";

            // Nivel 1: S1 y S2 (independientes)
            thread *h1 = new thread(S1);
            thread *h2 = new thread(S2);

            // Nivel 2: S3 depende de S1, S4 depende de S2
            thread *h3 = new thread(S3, h1);
            thread *h4 = new thread(S4, h2);

            // Nivel 3: S5 depende de S3, S6 depende de S4
            thread *h5 = new thread(S5, h3);
            thread *h6 = new thread(S6, h4);

            // Esperar a los hilos finales
            h5->join();
            h6->join();

            cout << "\n=== Procesamiento completado ===\n";
            mostrarArreglo();

            cout << "\nCadenas de transformacion:\n";
            cout << "Cadena 1: a[1]=" << a[1] << " -> a[3]=" << a[3]
                 << " -> a[5]=" << a[5] << " -> a[7]=" << a[7] << endl;
            cout << "Cadena 2: a[2]=" << a[2] << " -> a[4]=" << a[4]
                 << " -> a[6]=" << a[6] << " -> a[8]=" << a[8] << endl;

            // Liberar memoria
            delete h1;
            delete h2;
            delete h3;
            delete h4;
            delete h5;
            delete h6;

            break;
        }

        case 2:
            cout << "Saliendo..." << endl;
            break;

        default:
            cout << "Opcion invalida." << endl;
        }

    } while (opcion != 2);

    return 0;
}

/*
ESTRUCTURA DEL PROGRAMA:
- S1 y S2 ejecutan en paralelo (Nivel 1)
- S3 espera a S1, S4 espera a S2 (Nivel 2)
- S5 espera a S3, S6 espera a S4 (Nivel 3)

DEPENDENCIAS:
S1 -> S3 -> S5 (cadena de a[1] -> a[3] -> a[5] -> a[7])
S2 -> S4 -> S6 (cadena de a[2] -> a[4] -> a[6] -> a[8])

*/