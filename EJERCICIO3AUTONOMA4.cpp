/*3. Escribe un programa en C++ que determine cuántos elementos de la 
serie de Fibonacci se encuentran en el rango entre 1000 y 2000. 
El programa debe usar funciones recursivas para: 
• Generar los números de la serie de Fibonacci. 
• Contar cuántos de esos números están dentro del rango solicitado.*/

#include <iostream>
using namespace std;
int fibonacci(int n) {

    if (n == 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int contar_en_rango(int indice, int min, int max) 
{
    int valorActual = fibonacci(indice);   // Generamos el valor actual usando la primera función recursiva
 
    if (valorActual > max) // Si el valor actual excede el límite superior (2000),paramos la recursión porque la serie es creciente.
    {
        return 0;
    }

    int esValido = 0;  // Verificamos si está dentro del rango [1000, 2000]
    if (valorActual >= min) 
    {
        cout << " -> Numero encontrado dentro del rango: " << valorActual << endl;  // Imprimimos el número encontrado para verificar
        esValido = 1;
    }

    return esValido + contar_en_rango(indice + 1, min, max);    // Sumamos el resultado actual (1 o 0) 
}

int main() 
{
    int min = 1000;
    int max = 2000;
    cout << "Calculando elementos de Fibonacci entre " << min << " y " << max << "..." << endl;
    int total = contar_en_rango(0, min, max); // Iniciamos la cuenta recursiva desde el índice 0
    cout << "Total de numeros de Fibonacci en el rango: " << total << endl;
    return 0;
}