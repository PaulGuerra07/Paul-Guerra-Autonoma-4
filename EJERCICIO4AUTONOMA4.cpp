/*4. Escribe un programa en C++ que reciba un ángulo en grados y calcule  
el valor del seno y el coseno de ese ángulo utilizando la serie de Taylor. 
Para ello, implementa funciones recursivas. */

#include <iostream>
#include <cmath>
using namespace std;

double potencia(double x, int n) 
{
    if (n == 0) return 1.0;            // Caso base de la potencia
    return x * potencia(x, n - 1);     // Potencia calculada de forma recursiva
}

long long factorial(int n) 
{
    if (n <= 1) return 1;              // Caso base del factorial
    return n * factorial(n - 1);       // Factorial recursivo
}

double termino_seno(double x, int n)   // Calcula el término n-ésimo de la serie de Taylor del seno
{
    
    return (n % 2 == 0 ? -1 : 1) * potencia(x, 2 * n + 1) / factorial(2 * n + 1); // Fórmula del término: (-1)^n * x^(2n+1) / (2n+1)!
}

double seno_Taylor(double x, int n, int terminoActual = 0)
{
    if (terminoActual > n) return 0;   // Condición de parada de la recursión

    // Suma recursiva de los términos de la serie de Taylor
    return termino_seno(x, terminoActual) + 
           seno_Taylor(x, n, terminoActual + 1);
}

double termino_coseno(double x, int n) // Calcula el término n-ésimo del coseno
{
    
    return (n % 2 == 0 ? 1 : -1) * potencia(x, 2 * n) / factorial(2 * n);// Fórmula del término: (-1)^n * x^(2n) / (2n)!
}

double coseno_Taylor(double x, int n, int terminoActual = 0)
{
    if (terminoActual > n) return 0;
    return termino_coseno(x, terminoActual) + coseno_Taylor(x, n, terminoActual + 1);  // Suma recursiva de la serie del coseno
}
int main() 
{
    double grados;
    cout << "Ingrese angulo en grados: ";
    cin >> grados;

    double radianes = grados * M_PI / 180.0;  // Conversión esencial de grados a radianes

    cout << "sen(" << grados << "°) ≈ " // Llamadas principales que resuelven el ejercicio usando series de Taylor
         << seno_Taylor(radianes, 15) << endl;

    cout << "cos(" << grados << "°) ≈ " 
         << coseno_Taylor(radianes, 15) << endl;

    return 0;
}
