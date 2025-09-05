#include <iostream>
#include <thread>
#include <cmath>

using namespace std;

// Variables globales
float a, b, c;
float temp1, temp2, temp3, temp4, temp5, temp6, temp7;
float x1, x2;

// --- Nivel 1 ---
void S1()
{
    temp1 = b * b;
    cout << "S1 ejecutado: temp1 = b² = " << temp1 << endl;
}

void S2()
{
    temp2 = 4 * a * c;
    cout << "S2 ejecutado: temp2 = 4ac = " << temp2 << endl;
}

void S5()
{
    temp5 = 2 * a;
    cout << "S5 ejecutado: temp5 = 2a = " << temp5 << endl;
}

// --- Nivel 2 ---
void S3(thread &h1, thread &h2)
{
    h1.join(); // Espera a S1
    h2.join(); // Espera a S2
    temp3 = temp1 - temp2;
    cout << "S3 ejecutado: temp3 = b² - 4ac = " << temp3 << endl;
}

// --- Nivel 3 ---
void S4(thread &h3)
{
    h3.join(); // Espera a S3
    temp4 = sqrt(temp3);
    cout << "S4 ejecutado: temp4 = √(b²-4ac) = " << temp4 << endl;
}

// --- Nivel 4 ---
void S6()
{
    // Ya no espera h4 - el join() se hizo en main()
    temp6 = -b + temp4;
    cout << "S6 ejecutado: temp6 = -b+√(...) = " << temp6 << endl;
}

void S7()
{
    // Ya no espera h4 - el join() se hizo en main()
    temp7 = -b - temp4;
    cout << "S7 ejecutado: temp7 = -b-√(...) = " << temp7 << endl;
}

// --- Nivel 5 ---
void S8()
{
    // Ya no espera h6 ni h5 - los join() se hicieron en main()
    x1 = temp6 / temp5;
    cout << "S8 ejecutado: x1 = " << x1 << endl;
}

void S9()
{
    // Ya no espera h7 ni h5 - los join() se hicieron en main()
    x2 = temp7 / temp5;
    cout << "S9 ejecutado: x2 = " << x2 << endl;
}

int main()
{
    int opcion = 0;

    do
    {
        cout << "\n=== Menu ===" << endl;
        cout << "1. Ejecutar formula cuadratica en paralelo" << endl;
        cout << "2. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
        {
            cout << "Ingrese coeficientes de la ecuacion ax² + bx + c = 0:" << endl;
            cout << "a: ";
            cin >> a;
            cout << "b: ";
            cin >> b;
            cout << "c: ";
            cin >> c;

            if (a == 0)
            {
                cout << "Error: 'a' no puede ser 0 (no es ecuacion cuadratica)" << endl;
                break;
            }

            float discriminante = b * b - 4 * a * c;
            if (discriminante < 0)
            {
                cout << "Error: discriminante negativo (raíces complejas)" << endl;
                break;
            }

            cout << "\nEstado inicial:" << endl;
            cout << "Ecuacion: " << a << "x² + " << b << "x + " << c << " = 0" << endl;
            cout << "=== Iniciando procesamiento ===" << endl;

            // Nivel 1: S1, S2, S5 en paralelo
            cout << "Nivel 1: Ejecutando S1, S2, S5 en paralelo..." << endl;
            thread h1(S1);
            thread h2(S2);
            thread h5(S5);

            // Nivel 2: S3 (espera a S1 y S2)
            cout << "Nivel 2: Ejecutando S3..." << endl;
            thread h3(S3, ref(h1), ref(h2));

            // Nivel 3: S4 (espera a S3)
            cout << "Nivel 3: Ejecutando S4..." << endl;
            thread h4(S4, ref(h3));
            h4.join(); // CRÍTICO: Esperar que S4 termine antes del Nivel 4

            // Nivel 4: S6 y S7 en paralelo (ya no necesitan esperar h4)
            cout << "Nivel 4: Ejecutando S6, S7 en paralelo..." << endl;
            thread h6(S6); // Sin parámetros
            thread h7(S7); // Sin parámetros
            h6.join();     // Esperar S6
            h7.join();     // Esperar S7
            h5.join();     // CRÍTICO: Esperar S5 antes del Nivel 5

            // Nivel 5: S8 y S9 en paralelo
            cout << "Nivel 5: Ejecutando S8, S9 en paralelo..." << endl;
            thread h8(S8); // Sin parámetros
            thread h9(S9); // Sin parámetros

            // Esperar resultados finales
            h8.join();
            h9.join();

            cout << "\n=== RESULTADOS ===" << endl;
            cout << "x1 = " << x1 << endl;
            cout << "x2 = " << x2 << endl;

            // Verificación
            cout << "\nVerificacion:" << endl;
            cout << "f(x1) = " << a * x1 * x1 + b * x1 + c << endl;
            cout << "f(x2) = " << a * x2 * x2 + b * x2 + c << endl;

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
