#include <iostream>
#include <string>
#include <ctime>

int main() {
    // Declarar la variable para almacenar el nombre
    std::string nombre;

    // Solicitar el nombre al usuario
    std::cout << "Por favor, ingresa tu nombre (o nombres): ";
    
    // Usar getline para capturar toda la linea, incluyendo espacios
    std::getline(std::cin, nombre);

    // Obtener el tiempo actual del sistema
    std::time_t tiempo_actual = std::time(nullptr);

    // Saludar al usuario
    std::cout << "\n¡Hola, " << nombre << "!" << std::endl;
    
    // Imprimir la fecha y hora (asctime y localtime formatean la salida de forma legible)
    std::cout << "La fecha y hora actual es: " << std::asctime(std::localtime(&tiempo_actual));

    return 0;
}