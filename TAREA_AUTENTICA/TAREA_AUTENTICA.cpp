/*Tarea Auténtica. Lógica de control para el acceso tecnológico en zonas rurales.
Desarrolla un programa en lenguaje C++ que permita, desde un administrador,
el registro de los usuarios que ingresan a las instalaciones con equipos de cómputo.
El programa, en su primera fase de desarrollo, debe considerar lo siguiente:
Definición de variables, Menú de usuario, Lógica de validación, Ciclo de continuidad y Comentarios.
*/
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// Estructura para almacenar la información de cada usuario, definicion de variables.
struct Usuario {
    int id;             // ID del usuario
    int numeroPC;       // Número de PC asignada
    int tiempoUso;      // Tiempo de uso en minutos
    string nivelEstudio; // Nivel de estudio (primaria, secundaria, etc.)
};

//Funcion para guardar los datos de los usuarios en un archivo de texto
void guardarDatosEnArchivo(const vector<Usuario>& usuarios) {
    ofstream archivo("usuarios.txt"); // Abrir el archivo para escribir los datos de los usuarios
    if (archivo.is_open()) { // Verificar si el archivo se abrió correctamente
        // Escribir los encabezados de las columnas en el archivo
        archivo << left << setw(10) << "ID"
            << left << setw(15) << "Número PC"
            << left << setw(15) << "Tiempo Uso"
            << left << setw(20) << "Nivel Estudio" << endl;
        archivo << string(60, '-') << endl; // Línea separadora

        // Escribir los datos de cada usuario en el archivo
        for (const auto& usuario : usuarios) {
            archivo << left << setw(10) << usuario.id
                << left << setw(15) << usuario.numeroPC
                << left << setw(15) << usuario.tiempoUso
                << left << setw(20) << usuario.nivelEstudio << endl;
        }
        archivo.close(); // Cerrar el archivo después de escribir los datos
    }
    else {
        cout << "Error: No se pudo abrir el archivo para guardar los datos." << endl; // Mensaje de error si no se pudo abrir el archivo
    }
}
// Función para registrar el ingreso de un usuario
void registrarIngreso(vector<Usuario>& usuarios) {
    Usuario nuevoUsuario; // Crear una instancia de Usuario para almacenar los datos del nuevo usuario

    // Validar el ID del usuario
    do {
        cout << "Ingrese el ID del usuario (mayor a 0): ";
        cin >> nuevoUsuario.id;
        if (nuevoUsuario.id <= 0) {
            cout << "Error: El ID del usuario debe ser mayor a 0. Por favor, intente nuevamente." << endl;
        }
    } while (nuevoUsuario.id <= 0); // Repetir hasta que se ingrese un ID válido

    // Validar el número de PC
    do {
        cout << "Ingrese el numero de PC (entre 1 y 20): ";
        cin >> nuevoUsuario.numeroPC;
        if (nuevoUsuario.numeroPC < 1 || nuevoUsuario.numeroPC > 20) {
            cout << "Error: El numero de PC debe estar entre 1 y 20. Por favor, intente nuevamente." << endl;
        }
    } while (nuevoUsuario.numeroPC < 1 || nuevoUsuario.numeroPC > 20); // Repetir hasta que se ingrese un número de PC válido

    // Solicitar el tiempo de uso en minutos
    cout << "Ingrese el tiempo de uso en minutos: ";
    cin >> nuevoUsuario.tiempoUso;

    // Solicitar el nivel de estudio
    cout << "Ingrese el nivel de estudio (primaria, secundaria, etc.): ";
    cin >> nuevoUsuario.nivelEstudio;

    // Agregar el nuevo usuario al vector de usuarios registrados
    usuarios.push_back(nuevoUsuario);
    // Guardar los datos actualizados en el archivo
    guardarDatosEnArchivo(usuarios);
}
// Función para consultar la disponibilidad de equipos (estático)
void consultarDisponibilidad() {
    cout << "Disponibilidad de equipos:" << endl;
    cout << "Numero de PC: 1-20" << endl;
    cout << "Todos los equipos están disponibles." << endl; // Información estática sobre la disponibilidad
}
//Funcion para consultar la disponibilidad de equipos (dinámico, basado en los usuarios registrados)
void consultarDisponibilidadDinamico(const vector<Usuario>& usuarios) {
    vector<bool> disponibilidad(20, true); // Vector para rastrear la disponibilidad de cada PC (inicialmente todas disponibles)
    // Marcar las PCs que están en uso según los usuarios registrados
    for (const auto& usuario : usuarios) {
        if (usuario.numeroPC >= 1 && usuario.numeroPC <= 20) {
            disponibilidad[usuario.numeroPC - 1] = false; // Marcar la PC como no disponible
        }
    }
    // Mostrar la disponibilidad de cada PC
    cout << "Disponibilidad de equipos:" << endl;
    for (int i = 0; i < 20; ++i) {
        cout << "Numero de PC " << (i + 1) << ": " << (disponibilidad[i] ? "Disponible" : "No disponible") << endl;
    }
}
int main() {
    vector<Usuario> usuarios; // Vector para almacenar los usuarios registrados
    char opcion; // Variable para almacenar la opción seleccionada por el administrador
    char continuar; // Variable para controlar la continuidad del programa

    do {
        // Desplegar el menú de opciones
        cout << "Menu de usuario:" << endl;
        cout << "1. Registrar ingreso" << endl;
        cout << "2. Consultar disponibilidad de equipos (estatico)" << endl;
        cout << "3. Consultar disponibilidad de equipos (dinamico)" << endl;
        cout << "4. Salir del sistema" << endl;
        cout << "Seleccione una opcion (1-4): ";
        cin >> opcion;

        bool opcionValida = false;
        while (!opcionValida) { // El while se repite y vuelve a pedir la opción, para validar que el administrador ingrese una opción correcta (1-4)
            cout << "Seleccione una opcion (1-4): ";
            cin >> opcion;

            if (opcion >= '1' && opcion <= '4') {
                opcionValida = true; // Salimos del while porque la opción es correcta
            }
            else {
                cout << "Error: Opcion invalida. Intente de nuevo." << endl;

            }
        }

        // Procesar la opción seleccionada utilizando switch
        switch (opcion) {
        case '1':
            registrarIngreso(usuarios); // Llamar a la función para registrar el ingreso de un usuario
            break;
        case '2':
            consultarDisponibilidad(); // Llamar a la función para consultar la disponibilidad de equipos
            break;
        case '3':
            consultarDisponibilidadDinamico(usuarios); // Llamar a la función para consultar la disponibilidad de equipos de forma dinámica
            break;
        case '4':
            cout << "Saliendo del sistema..." << endl; // Mensaje de salida
            return 0; // Terminar el programa
        default:
            cout << "Error: Opción invalida. Por favor, seleccione una opcion valida (1-4)." << endl; // Mensaje de error para opciones inválidas
            break;
        }

        // Preguntar al administrador si desea registrar otro acceso
        cout << "¿Desea registrar otro acceso? (S/N): ";
        cin >> continuar;
    } while (continuar == 'S' || continuar == 's'); // Continuar el ciclo si la respuesta es 'S' o 's'

    return 0; // Terminar el programa
}
