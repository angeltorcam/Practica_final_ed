#include "../include/SistemaMatriculas.h"
#include <limits>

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
    cout << "17. Mostrar numero de estudiantes matriculados en una asignatura" << endl;
    cout << "18. Listar estudiantes en lista de espera de una asignatura" << endl;
    cout << "19. Mostrar estadisticas" << endl;
    cout << "0. Salir" << endl;
}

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
            string nombreAsig;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsig);
            int aforo = sistema.getAforo(nombreAsig);
            int matriculados = sistema.numeroEstudiantesMatriculados(nombreAsig);
            if (aforo != 0) {
                cout << "Número de estudiantes matriculados en la asignatura " << nombreAsig << ": " << matriculados << "/" << aforo << endl;
            } else {
                cout << "La asignatura " << nombreAsig << " no existe o no tiene aforo definido." << endl;
            }
            break;
        }
        case 18: {
            string nombreAsignatura;
            cout << "Ingrese el nombre de la asignatura: ";
            getline(cin, nombreAsignatura);
            sistema.listarEstudiantesEnListaEspera(nombreAsignatura);
            break;
        }
        case 19:
            sistema.mostrarEstadisticas();
            break;
        default:
            if(opcion!=0)
                cout << "Opción no válida. " << endl;
            break;
    }
} while (opcion != 0);

return 0;

/*
rutas:
data/estudiantes.txt
data/asignaturas.txt
data/matriculas.txt
*/

/**sistema.listarEstudiantes();
sistema.listarAsignaturas();
cout << "--------------------" << endl;
sistema.listarEstudiantesMatriculados("Estructura de Datos");
cout << "--------------------" << endl;
sistema.listarEstudiantesMatriculados("Inteligencia Artificial");
cout << "--------------------" << endl;
sistema.listarEstudiantesMatriculados("Programación");
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(1);
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(2);
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(3);

// Datos de prueba
cout << "--------------------" << endl;
cout << "probar alta y crear asignatura:" << endl;
cout << "--------------------" << endl;
sistema.altaEstudiante(1, "Ana");
sistema.altaEstudiante(2, "Luis");
sistema.altaEstudiante(3, "María");
sistema.crearAsignatura("Estructuras de Datos");
sistema.crearAsignatura("Metodología");

cout << "--------------------" << endl;
cout << "probar listados:" << endl;
cout << "--------------------" << endl;
sistema.listarEstudiantes();
sistema.listarAsignaturas();

cout << "--------------------" << endl;
cout << "probar matricular:" << endl;
cout << "--------------------" << endl;
sistema.matricular(1, "Estructuras de Datos");
sistema.matricular(2, "Estructuras de Datos");
sistema.matricular(3, "Estructuras de Datos");
sistema.matricular(3, "Metodología");

cout << "--------------------" << endl;
cout << "probar listados de matriculacion:" << endl;
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(3);
sistema.listarEstudiantesMatriculados("Estructuras de Datos");

cout << "--------------------" << endl;
cout << "probar desmatriculacion:" << endl;
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(3);
cout << "--------------------" << endl;
cout << "probar baja estudiante:" << endl;
cout << "--------------------" << endl;
sistema.bajaEstudiante(3);
cout << "--------------------" << endl;
cout << "probar listar acciones:" << endl;
cout << "--------------------" << endl;
sistema.listarAcciones();

cout << "--------------------" << endl;
cout << "Listado de comprobacion:" << endl;
cout << "--------------------" << endl;
sistema.listarEstudiantes();
cout << "--------------------" << endl;
cout << "Deshaciendo acción:" << endl;
cout << "--------------------" << endl;
sistema.deshacerAccion();
cout << "--------------------" << endl;
cout << "Listado de comprobacion:" << endl;
cout << "--------------------" << endl;
sistema.listarEstudiantes();
cout << "--------------------" << endl;
cout << "Listado de comprobacion:" << endl;
cout << "--------------------" << endl;
sistema.listarAsignaturasMatriculadas(3);
cout << "--------------------" << endl;
cout << "probar listar acciones:" << endl;
cout << "--------------------" << endl;
sistema.listarAcciones();*/
}