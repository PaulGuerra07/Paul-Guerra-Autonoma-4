/*Escribe una función recursiva que genere todas las permutaciones 
posibles de una cadena de texto.  
Por ejemplo:  
Entrada: "abc".  
Salida:  
abc    
acb    
bac    
bca    
cab    
cba    
La cadena puede ser de 2 caracteres en adelante sin restricciones de 
cantidad de caracteres. */

#include <iostream>
#include <string>
using namespace std;

// Función recursiva que genera todas las permutaciones
void permutaciones(string str, int inicio, int fin) 
{
    if (inicio == fin) {               // Caso base: ya está completa la permutación
        cout << str << " ";
    } else {
        for (int i = inicio; i <= fin; i++) {
           
            swap(str[inicio], str[i]); // Intercambiar caracteres
            
            permutaciones(str, inicio + 1, fin);// Llamada recursiva para el siguiente posición
          
            swap(str[inicio], str[i]);  // Deshacer el intercambio
        }
    }
}

int main() 
{
    string s;
    cout << "Ingrese cadena: ";
    cin >> s;
    
    cout << "Permutaciones de " << s << ": " << endl;
    permutaciones(s, 0, s.length() - 1);
    cout << endl;
    return 0;
}