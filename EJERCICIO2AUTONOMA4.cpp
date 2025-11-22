/*2. Escribe un programa en C++ que reciba un número entero positivo n y 
muestre el número primo más grande que sea menor que n, usando 
funciones recursivas.*/

#include <iostream>
using namespace std;


bool primo(int n, int divisor = 2)          // Verifica si un número es primo
{
    if (n <= 1) return false;
    if (divisor * divisor > n) return true;           // Caso base
    if (n % divisor == 0) return false;
    return primo(n, divisor + 1);                   // Recursión
}

int mayor_primoMenor_que(int n, int candidato) // Encuentra el mayor primo menor que n
{
    if (candidato < 2) return -1;                     // No hay primos
    if (primo(candidato)) return candidato;        // Caso base: lo encontramos
    return mayor_primoMenor_que(n, candidato - 1);      // Recursión
}

int main() 
{
    int n;
    cout << "Ingrese n: ";
    cin >> n;
    int resultado = mayor_primoMenor_que(n, n - 1);
    if (resultado != -1)
        cout << "El mayor primo menor que " << n << " es: " << resultado << endl;
    else
        cout << "No existe primo menor que " << n << endl;
    return 0;
}