#include <iostream>
#include <thread>

using namespace std;

// Variables globales
float a, b, c, d;
float temp1, temp2, temp3, x_result;

// Funciones del Nivel 1
void S1()
{
    temp1 = a * b;
    cout << "S1 ejecutado: temp1 = " << temp1 << endl;
}

// Funciones del Nivel 2
void S2()
{
    temp2 = temp1 + c;
    cout << "S2 ejecutado: temp2 = " << temp2 << endl;
}

void S3()
{
    temp3 = temp1 - d;
    cout << "S3 ejecutado: temp3 = " << temp3 << endl;
}

// Funciones del Nivel 3
void S4(thread &h2, thread &h3)
{
    h2.join();
    h3.join();
    x_result = temp2 / temp3;
    cout << "S4 ejecutado: x = " << x_result << endl;
}

void mostrarVariables()
{
    cout << "Estado de variables: ";
    cout << "temp1=" << temp1 << ", temp2=" << temp2
         << ", temp3=" << temp3 << ", x=" << x_result << endl;
}

int main()
{
    int opcion = 0;

    do
    {
        cout << "\n=== Menu ===\n";
        cout << "1. Ejecutar calculo paralelo por niveles\n";
        cout << "2. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
        {
            cout << "Ingrese valores iniciales:\n";
            cout << "a: ";
            cin >> a;
            cout << "b: ";
            cin >> b;
            cout << "c: ";
            cin >> c;
            cout << "d: ";
            cin >> d;

            // Verificar división por cero
            if (a * b - d == 0)
            {
                cout << "Error: Division por cero\n";
                break;
            }

            // Inicializar variables temporales
            temp1 = temp2 = temp3 = x_result = 0;

            cout << "\nEstado inicial:" << endl;
            cout << "Valores: a=" << a << ", b=" << b
                 << ", c=" << c << ", d=" << d << endl;

            cout << "\n=== Iniciando procesamiento ===\n";

            // Nivel 1: S1 (debe ejecutarse primero)
            thread h1(S1);
            h1.join(); // Esperar a que termine S1

            // Nivel 2: S2 y S3 pueden ejecutarse en paralelo
            thread h2(S2);
            thread h3(S3);

            // Nivel 3: S4 (espera a h2 y h3 dentro de S4)
            thread h4(S4, ref(h2), ref(h3));
            h4.join();

            cout << "\n=== Procesamiento completado ===\n";
            mostrarVariables();

            cout << "\nCadena:\n";
            cout << "a*b=" << temp1 << " -> (temp1+c)=" << temp2
                 << " -> x=" << x_result << endl;
            cout << "a*b=" << temp1 << " -> (temp1-d)=" << temp3
                 << " -> x=" << x_result << endl;

            // Verificación
            float verificacion = (a * b + c) / (a * b - d);
            cout << "Verificacion: x = " << verificacion << endl;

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
