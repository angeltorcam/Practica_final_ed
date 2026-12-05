/**
 * @file SistemaMatriculas.h
 * @brief cabecera del TDA SistemaMatriculas
 */

#ifndef _SISTEMAMATRICULAS_H
#define _SISTEMAMATRICULAS_H


#include "estudiante.h"
#include "asignatura.h"
#include "accion.h"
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

vector<string> acciones; // Vector para almacenar las acciones realizadas

vector<Accion> historialAcciones; // Historial de acciones para deshacer

public:

/* --- Gestión de estudiantes --- */
void altaEstudiante(int id, const string& nombre);
void bajaEstudiante(int id);

/* --- Gestión de asignaturas --- */
void crearAsignatura(const string& nombre);

void eliminarAsignatura(const string& nombre);

void matricular(int id,const string& asignatura, bool desdefuera=false);

void desmatricular(int id, const string& asignatura, bool desdefuera=false);

void listarEstudiantesMatriculados(const string& nombreAsignatura);

void listarAsignaturasMatriculadas(int idEstudiante);

void listarEstudiantes();
void listarAsignaturas();
void listarAcciones() const ;
void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura);  
void deshacerAccion();  

};

#endif 