#include <iostream>
#include <iomanip> // Necesaria para manipular el formato de salida (decimales)

int main() {
    // 1. Explicación inicial del programa
    std::cout << "========================================================\n";
    std::cout << "Bienvenido. Este programa calcula el promedio de tres\n";
    std::cout << "numeros ingresados por el usuario y muestra el resultado\n";
    std::cout << "exacto con dos decimales.\n";
    std::cout << "========================================================\n\n";

    // Declaración de variables usando 'double' para permitir números con decimales
    double num1, num2, num3;

    // 2. Solicitar los números al usuario
    std::cout << "Por favor, ingresa el primer numero: ";
    std::cin >> num1;
    
    std::cout << "Por favor, ingresa el segundo numero: ";
    std::cin >> num2;
    
    std::cout << "Por favor, ingresa el tercer numero: ";
    std::cin >> num3;

    // 3. Calcular el promedio
    // Al usar variables de tipo double, la división conservará los decimales correctamente.
    double promedio = (num1 + num2 + num3) / 3.0;

    // 4. Configurar la salida para mostrar exactamente dos decimales
    std::cout << std::fixed << std::setprecision(2);

    // 5. Imprimir el resultado final
    std::cout << "\nEl promedio de los tres numeros es: " << promedio << std::endl;

    return 0;
}