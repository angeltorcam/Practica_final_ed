<<<<<<< HEAD
/**
 * @file SistemaMatriculas.h
 * @brief cabecera del TDA SistemaMatriculas
 */

#ifndef _SISTEMAMATRICULAS_H
#define _SISTEMAMATRICULAS_H


#include "estudiante.h"
#include "asignatura.h"
#include "accion.h"
#include <cctype>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <map>
#include <set>



using namespace std;

class SistemaMatriculas {
private:
// ID -> Estudiante
map<int, Estudiante> estudiantes;

// Asignaturas únicas
map<string, Asignatura> asignaturas;

// Asignatura -> IDs estudiantes
map<string, set<int>> matriculas;


vector<Accion> historialAcciones; // Historial de acciones para deshacer

void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura);  
public:

/* --- Gestión de estudiantes --- */
void altaEstudiante(int id, const string& nombre,bool registrar=false);
void bajaEstudiante(int id,bool registrar=false);

/* --- Gestión de asignaturas --- */
void crearAsignatura(const string& nombre, bool registrar=false);

void eliminarAsignatura(const string& nombre,bool registrar=false);

void matricular(int id,const string& asignatura, bool registrar=false);

void desmatricular(int id, const string& asignatura, bool registrar=false);

void listarEstudiantesMatriculados(const string& nombreAsignatura);

void listarAsignaturasMatriculadas(int idEstudiante);

void listarEstudiantes();
void listarAsignaturas();
void listarAcciones() const ;
void deshacerAccion();  

};

=======
/**
 * @file SistemaMatriculas.h
 * @brief cabecera del TDA SistemaMatriculas
 */

#ifndef _SISTEMAMATRICULAS_H
#define _SISTEMAMATRICULAS_H


#include "estudiante.h"
#include "asignatura.h"
#include "accion.h"
#include <list>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>



using namespace std;

class SistemaMatriculas {
private:
// ID -> Estudiante
map<int, Estudiante> estudiantes;

// Asignaturas únicas
map<string, Asignatura> asignaturas;

// Asignatura -> IDs estudiantes
map<string, set<int>> matriculas;


vector<Accion> historialAcciones; // Historial de acciones para deshacer

public:

/* --- Gestión de estudiantes --- */
void altaEstudiante(int id, const string& nombre,bool desdedeshacer=false);
void bajaEstudiante(int id,bool desdedeshacer=false);

/* --- Gestión de asignaturas --- */
void crearAsignatura(const string& nombre, bool desdedeshacer=false);

void eliminarAsignatura(const string& nombre,bool desdedeshacer=false);

void matricular(int id,const string& asignatura, bool desdefuera=false);

void desmatricular(int id, const string& asignatura, bool desdefuera=false);

void listarEstudiantesMatriculados(const string& nombreAsignatura);

void listarAsignaturasMatriculadas(int idEstudiante);

void listarEstudiantes();
void listarAsignaturas();
void listarAcciones() const ;
void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura);  
void deshacerAccion();  

/**
 * @brief Obtiene el expediente de un estudiante.
 * @param id El ID del estudiante.
 * @return Una lista de strings que representa el expediente del estudiante.
 */
list<string> obtenerExpediente(int id) const;  


/**
 * @brief Muestra el expediente de un estudiante.
 * @param id El ID del estudiante.
 */
void mostrarExpediente(int id) const;
};

>>>>>>> c19b8a35820d440d8a3e69367882faa90e29caff
#endif 