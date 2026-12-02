#include "../include/SistemaMatriculas.h"

int main() {
SistemaMatriculas sistema;

// Datos de prueba
sistema.altaEstudiante(1, "Ana");
sistema.altaEstudiante(2, "Luis");
sistema.altaEstudiante(3, "María");

sistema.crearAsignatura("Estructuras de Datos");
sistema.crearAsignatura("Metodología");

sistema.matricular(1, "Estructuras de Datos");
sistema.matricular(2, "Estructuras ec ");
sistema.matricular(3, "Metodología");

// ...
return 0;

}