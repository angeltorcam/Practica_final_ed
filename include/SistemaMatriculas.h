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
#include <unordered_map>
#include <set>
#include <deque>



using namespace std;

class SistemaMatriculas {
    private:
        // ID -> Estudiante
        map<int, Estudiante> estudiantes;

        // Asignaturas únicas
        map<string, Asignatura> asignaturas;

        // Asignatura -> IDs estudiantes
        map<string, set<int>> matriculas;

        // Asignatura -> Aforo
        map<string, int> aforos;

        // Asignatura -> Lista de espera (IDs estudiantes)
        map<string, deque<int>> listaEspera;

        unordered_map<int, int> asignaturasPorAlumno; // Almacena el número de asignaturas por estudiante

        vector<Accion> historialAcciones; // Historial de acciones para deshacer

        void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura, int aforo);  
    public:

        int getAforo(const string& nombreAsignatura);

        /* --- Gestión de estudiantes --- */
        void altaEstudiante(int id, const string& nombre,bool registrar=false);
        void bajaEstudiante(int id,bool registrar=false);

        /* --- Gestión de asignaturas --- */
        void crearAsignatura(const string& nombre, int aforo,bool registrar=false);

        void eliminarAsignatura(const string& nombre,bool registrar=false);

        void matricular(int id,const string& asignatura, bool registrar=false);

        void desmatricular(int id, const string& asignatura, bool registrar=false);

        void listarEstudiantesMatriculados(const string& nombreAsignatura);

        int numeroEstudiantesMatriculados(const string& nombreAsignatura);

        void listarAsignaturasMatriculadas(int idEstudiante);

        void listarEstudiantes();
        void listarAsignaturas();
        void listarAcciones() const ;

        void listarEstudiantesEnListaEspera(const string& nombreAsignatura);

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


        /**
        * @brief Devuelve el numero de asignaturas de un alumno
        * @param id El ID del estudiante.
        * @return El número de asignaturas del estudiante.
        */
        int getNumeroAsignaturasMatriculadas(int id) const;


        /**
        * @brief Muestra estadísticas del sistema de matrículas.
        */
        void mostrarEstadisticas() const;
};

#endif 