#include "../include/SistemaMatriculas.h"

int main() {
SistemaMatriculas sistema;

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
sistema.listarAcciones();
return 0;

}