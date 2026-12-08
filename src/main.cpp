/**
 * @file main.cpp
 * @brief programa principal con el menu para usar el sistema de matriculas
 * @author Angel Tortosa Camara, Victor Caravaca Muñoz, Nerea Lopez Roelas
 */

#include "../include/SistemaMatriculas.h"
#include <limits>

/**
 * @brief lee los estudiantes de un fichero y los da de alta
 * @param sistema el sistema de matriculas
 * @param fichero ruta del archivo
 */
void cargarEstudiantes(SistemaMatriculas& sistema, const string& fichero) {
    ifstream f(fichero);
    if (!f) {
        cout << "No se pudo abrir el fichero. " << endl;
        return;
    }

    set<Estudiante> estudiantes;
    f >> estudiantes;
    for (const auto& e : estudiantes) {
        sistema.altaEstudiante(e.getId(), e.getNombre());
    }
}

/**
 * @brief lee las asignaturas de un fichero y las mete al sistema con su aforo
 * @param sistema el sistema de matriculas
 * @param fichero ruta del archivo
 */
void cargarAsignaturas(SistemaMatriculas& sistema, const string& fichero) {
    ifstream f(fichero);
    if (!f) {
        cout << "No se puedo abrir el fichero. " << endl;
        return;
    }

    set<Asignatura> asignaturas;
    f >> asignaturas;
    for (const auto& a : asignaturas) {
        sistema.crearAsignatura(a.getNombre(), a.getAforo());
    }
}

/**
 * @brief lee las matriculas de un fichero separado por tabuladores y matricula a los alumnos
 * @param sistema el sistema de matriculas
 * @param fichero ruta del archivo
 */
void cargarMatriculas(SistemaMatriculas& sistema, const string& fichero) {
    ifstream f(fichero);
    if (!f) {
        cout << "No se pudo abrir el fichero. " << endl;
        return;
    }

    string id, asignatura;
    while(getline(f, id, '\t') && getline(f, asignatura)) {
        cout << "Matriculando estudiante con ID: " << id << " en asignatura: " << asignatura << endl;
        try { sistema.matricular(stoi(id), asignatura); }
        catch (const exception&) { cout << "Línea inválida: " << id << endl; }
    }
}

/**
 * @brief pide un numero por teclado y comprueba que no metan letras ni cosas raras
 * @param mensaje lo que se imprime antes de leer
 * @return el entero leido
 */
int leerEntero(const string& mensaje) {
    int valor;
    cout << mensaje;                       
    while (!(cin >> valor)) {             
        cin.clear();                      
        cin.ignore(numeric_limits<streamsize>::max(), '\n');   
        cout << "Entrada no valida. " << mensaje;             
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');      
    return valor;                         
}

/**
 * @brief imprime las opciones del menu por consola
 */
void mostrarMenu() {
    cout << "\nSeleccione una opción:" << endl;
    cout << "1. Listar estudiantes" << endl;
    cout << "2. Listar asignaturas" << endl;
    cout << "3. Listar estudiantes matriculados en una asignatura" << endl;
    cout << "4. Listar asignaturas matriculadas por un estudiante" << endl;
    cout << "5. Dar de alta un estudiante" << endl;
    cout << "6. Dar de baja un estudiante" << endl;
    cout << "7. Crear una asignatura" << endl;
    cout << "8. Eliminar una asignatura" << endl;
    cout << "9. Matricular a un estudiante en una asignatura" << endl;
    cout << "10. Desmatricular a un estudiante de una asignatura" << endl;
    cout << "11. Cargar datos estudiantes desde archivo" << endl;
    cout << "12. Cargar datos asignaturas desde archivo" << endl;
    cout << "13. Cargar datos matriculas desde archivo" << endl;
    cout << "14. Listar acciones realizadas" << endl;
    cout << "15. Deshacer última acción" << endl;
    cout << "16. Mostrar expediente de un estudiante" << endl;
    cout << "17. Listar estudiantes en lista de espera de una asignatura" << endl;
    cout << "18. Mostrar estadisticas" << endl;
    cout << "0. Salir" << endl;
}

/**
 * @brief funcion principal, carga los datos iniciales y mantiene el bucle del menu hasta que se pulsa 0
 * @return 0 cuando acaba
 */
int main() {
SistemaMatriculas sistema;


int opcion;
cargarEstudiantes(sistema,"data/estudiantes.txt");
cargarAsignaturas(sistema,"data/asignaturas.txt");
cargarMatriculas(sistema,"data/matriculas.txt");
sistema.altaEstudiante(4,"angel");
sistema.matricular(4,"Inteligencia Artificial");
do {
    mostrarMenu();
    opcion = leerEntero("\nElija una opción: ");

    switch (opcion) {
        case 1:
            sistema.listarEstudiantes();
            break;
        case 2:
            sistema.listarAsignaturas();
            break;
        case 3: {
            string nombreAsig;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            sistema.listarEstudiantesMatriculados(nombreAsig);
            break;
        }
        case 4: {
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            sistema.listarAsignaturasMatriculadas(idEst);
            break;
        }
        case 5: {
            string nombreEst;
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            cout << "Ingrese el nombre del estudiante: ";
            getline(cin, nombreEst);
            sistema.altaEstudiante(idEst, nombreEst);
            break;
        }
        case 6: {
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            sistema.bajaEstudiante(idEst);
            break;
        }
        case 7: {
            string nombreAsig;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            int aforo = leerEntero("Ingrese el aforo de la asignatura: ");
            sistema.crearAsignatura(nombreAsig, aforo);
            break;
        }
        case 8: {
            string nombreAsig;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            sistema.eliminarAsignatura(nombreAsig);
            break;
        }
        case 9: {
            string nombreAsig;
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            sistema.matricular(idEst, nombreAsig);
            break;
        }
        case 10: {
            string nombreAsig;
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            sistema.desmatricular(idEst, nombreAsig);
            break;
        }
        case 11: {
            string ficheroEstudiantes;
            cout << "Ingrese la ruta del fichero de estudiantes: ";
            getline(cin, ficheroEstudiantes);
            cargarEstudiantes(sistema, ficheroEstudiantes);
            break;
        }
        case 12: {
            string ficheroAsignaturas;
            cout << "Ingrese la ruta del fichero de asignaturas: ";
            getline(cin, ficheroAsignaturas);
            cargarAsignaturas(sistema, ficheroAsignaturas);
            break;
        }
        case 13: {
            string ficheroMatriculas;
            cout << "Ingrese la ruta del fichero de matriculas: ";
            getline(cin, ficheroMatriculas);
            cargarMatriculas(sistema, ficheroMatriculas);
            break;
        }
        case 14:
            sistema.listarAcciones();
            break;
        case 15:
            sistema.deshacerAccion();
            break;
        case 16:{
            int idEst = leerEntero("Ingrese el ID del estudiante: ");
            sistema.mostrarExpediente(idEst);
            break;
        }
        case 17: {
            string nombreAsignatura;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsignatura);
            sistema.listarEstudiantesEnListaEspera(nombreAsignatura);
            break;
        }
        case 18:
            sistema.mostrarEstadisticas();
            break;
        default:
            if(opcion!=0)
                cout << "Opción no válida. " << endl;
            else
                cout<<"Saliendo..."<<endl;
            break;
    }
    if (opcion != 0) {
        cout << "\nPulsa Enter para continuar...";
        cin.get();
    }
} while (opcion != 0);

return 0;

/*
rutas:
data/estudiantes.txt
data/asignaturas.txt
data/matriculas.txt
*/

}