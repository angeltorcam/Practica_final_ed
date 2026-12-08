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

        /**
         * @brief Deshace una acción realizada en el sistema.
         * @param tipoAccion El tipo de acción a deshacer.
         * @param id El ID del estudiante involucrado.
         * @param nombre El nombre del estudiante involucrado.
         * @param asignatura La asignatura involucrada.
         * @param aforo El aforo de la asignatura.
         */
        void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura, int aforo);  
    public:

        /**
         * @brief Obtiene el aforo de una asignatura.
         * @param nombreAsignatura El nombre de la asignatura.
         * @return El aforo de la asignatura, o 0 si la asignatura no existe.
         */
        int getAforo(const string& nombreAsignatura);

        /* --- Gestión de estudiantes --- */

        /**
         * @brief Da de alta a un estudiante en el sistema.
         * @param id El ID del estudiante.
         * @param nombre El nombre del estudiante.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void altaEstudiante(int id, const string& nombre,bool registrar=false);

        /**
         * @brief Da de baja a un estudiante del sistema.
         * @param id El ID del estudiante.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void bajaEstudiante(int id,bool registrar=false);

        /* --- Gestión de asignaturas --- */

        /**
         * @brief Crea una nueva asignatura en el sistema.
         * @param nombre El nombre de la asignatura.
         * @param aforo El aforo de la asignatura.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void crearAsignatura(const string& nombre, int aforo,bool registrar=false);

        /**
         * @brief Elimina una asignatura del sistema.
         * @param nombre El nombre de la asignatura.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void eliminarAsignatura(const string& nombre,bool registrar=false);

        /**
         * @brief Matricula a un estudiante en una asignatura.
         * @param id El ID del estudiante.
         * @param asignatura El nombre de la asignatura.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void matricular(int id,const string& asignatura, bool registrar=false);

        /**
         * @brief Desmatricula a un estudiante de una asignatura.
         * @param id El ID del estudiante.
         * @param asignatura El nombre de la asignatura.
         * @param registrar Si es true, no se registra la acción en el historial.
         */
        void desmatricular(int id, const string& asignatura, bool registrar=false);

        /**
         * @brief Número de estudiantes matriculados en una asignatura.
         * @param nombreAsignatura El nombre de la asignatura.
         * @return El número de estudiantes matriculados.
         */
        int numeroEstudiantesMatriculados(const string& nombreAsignatura);

        /**
         * @brief Lista las asignaturas en las que está matriculado un estudiante.
         * @param idEstudiante El ID del estudiante.
         */
        void listarAsignaturasMatriculadas(int idEstudiante);

        /**
         * @brief Lista todos los estudiantes del sistema.
         */
        void listarEstudiantes();

        /**
         * @brief Lista todas las asignaturas del sistema.
         */
        void listarAsignaturas();

        /**
         * @brief Lista todas las acciones del historial.
         */
        void listarAcciones() const ;

        /**
         * @brief Lista los estudiantes en la lista de espera de una asignatura.
         * @param nombreAsignatura El nombre de la asignatura.
         */
        void listarEstudiantesEnListaEspera(const string& nombreAsignatura);

        /**
         * @brief Deshace la última acción realizada.
         */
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