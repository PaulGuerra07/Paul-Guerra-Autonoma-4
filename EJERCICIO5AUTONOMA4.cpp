/*Ejercicio 5
Implementa un programa en C++ llamado “Criptograma de los Números Perdidos” que resuelva lo siguiente:
Una antigua civilización dejó mensajes secretos donde cada letra representa un dígito distinto del 0 al 9 (criptoaritmética).
El usuario introduce una ecuación de suma con palabras (por ejemplo: CASA + PERRO = GATO), usando solo letras mayúsculas y sin repetir dígito para la misma letra.
El programa debe:

Encontrar y mostrar la única solución numérica posible (o decir que no existe o que hay varias).
Mostrar la suma resuelta con números como si fuera una suma escolar.
Contar cuántas soluciones válidas existen en total.
Usar backtracking recursivo para probar todas las combinaciones de dígitos.
Obligatorio incluir:
• Funciones (pueden usar funciones normales, sobrecargadas o 
plantillas). 
• Estructuras condicionales  
• Estructuras de repetición 
• Recursión   */   

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cmath>
using namespace std;

string palabras[3];                  // palabra1 + palabra2 = resultado
unordered_map<char, int> asignacion; // asignación letra -> dígito (inicialmente -1)
vector<char> letrasUnicas;           // lista de letras únicas a asignar
bool usado[10] = {false};            // marca qué dígitos (0-9) ya están en uso
long long soluciones = 0;            // contador de soluciones encontradas

template<typename T>// PLANTILLA: evalúa el valor numérico de una palabra según el mapa dado
T valorPalabra(const string& palabra, const unordered_map<char, T>& mapa) {
    T valor = 0;
    for (char c : palabra)
        valor = valor * 10 + mapa.at(c); // construye el número dígito a dígito
    return valor;
}


void mostrarSuma() // SOBRECARGA: muestra la suma en formato de palabras (antes de resolver)
{
    cout << "  " << palabras[0] << endl;
    cout << "+ " << palabras[1] << endl;
    cout << "  " << palabras[2] << endl << endl;
}

// SOBRECARGA: muestra la suma con los números resultantes (una solución)
void mostrarSuma(const unordered_map<char, int>& mapa) {
    auto num = [&](const string& p) { // imprime la palabra convertida con la asignación
        for (char c : p) cout << mapa.at(c);
    };
    
    cout << "     ";
    num(palabras[0]); cout << endl;
    cout << "   + ";
    num(palabras[1]); cout << endl;
    cout << "     ";
    num(palabras[2]); cout << endl << endl;
}

// RECURSION:
// intenta asignar dígitos a letrasUnicas[idx..end]
bool resolver(int idx) {
    if (idx == letrasUnicas.size()) {
        // todos los caracteres tienen asignación -> evaluar la suma numérica
        int n1 = valorPalabra(palabras[0], asignacion);
        int n2 = valorPalabra(palabras[1], asignacion);
        int res = valorPalabra(palabras[2], asignacion);
        
        // Evitar números con cero inicial (p.ej. "CASA" no puede empezar con 0)
        if ((palabras[0][0] != ' ' && asignacion[palabras[0][0]] == 0) ||
            (palabras[1][0] != ' ' && asignacion[palabras[1][0]] == 0) ||
            (asignacion[palabras[2][0]] == 0)) return false;
            
        if (n1 + n2 == res) {
            soluciones++;                    // contamos esta solución válida
            mostrarSuma(asignacion);         // mostramos la suma como en la escuela
            return true;                     // devuelve true (pero no corta el conteo)
        }
        return false;
    }

    char letra = letrasUnicas[idx];
   
    for (int digito = 0; digito <= 9; digito++)  // probar todos los dígitos disponibles (0..9)
    {
        if (!usado[digito]) {
            usado[digito] = true;           // marcar dígito como usado
            asignacion[letra] = digito;     // asignar temporalmente
            if (resolver(idx + 1))
            usado[digito] = false;          // backtrack: liberar el dígito
        }
    }
    asignacion.erase(letra);               // limpiar la asignación de esta letra
    return false;
}

int main() {
    cout << " CRIPTOGRAMA DE LOS NUMEROS PERDIDOS \n";
    cout << "Formato: PALABRA1 + PALABRA2 = RESULTADO\n";
    cout << "Ejemplo: CASA + PERRO = GATO\n\n";
    
    string entrada;
    cout << "Introduce la suma: ";
    getline(cin, entrada);
    
    // Parse simple (espera formato "A + B = C")
    size_t pos1 = entrada.find(" + ");
    size_t pos2 = entrada.find(" = ", pos1);
    palabras[0] = entrada.substr(0, pos1);
    palabras[1] = entrada.substr(pos1 + 3 + 1, pos2 - (pos1 + 4)); // extrae PALABRA2
    palabras[2] = entrada.substr(pos2 + 3);                        // extrae RESULTADO

    // Reunir letras únicas y preparar mapa (inicializamos con -1)
    string todas = palabras[0] + palabras[1] + palabras[2];
    for (char c : todas) {
        if (isalpha(c) && asignacion.find(c) == asignacion.end()) 
        {
            letrasUnicas.push_back(c);
            asignacion[c] = -1; // marca como sin asignar aún
        }
    }

    if (letrasUnicas.size() > 10)     // si hay más de 10 letras, no hay solución posible (dígitos 0..9)
    {
        cout << "Demasiadas letras unicas (max 10)" << endl;
        return 0;
    }
    cout << "Resolviendo:\n";
    mostrarSuma();        // muestra la suma en letras antes de resolver

    resolver(0);          // iniciar backtracking desde la primera letra

    cout << "Total de soluciones validas encontradas: " << soluciones << endl;
    if (soluciones == 0) cout << "No existe solucion :(\n";
    else if (soluciones > 1) cout << "Hay mas de una solucion!\n";

    return 0;
}