/**
 * @file SistemaMatriculas.h
 * @brief cabecera del TDA SistemaMatriculas
 * @author Angel Tortosa Camara, Victor Caravaca Muñoz, Nerea Lopez Roelas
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

/**
 * @class SistemaMatriculas
 * @brief clase principal que lleva toda la gestion de alumnos, asignaturas, matriculas, listas de espera y el deshacer
 */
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
         * @brief metodo privado que hace lo contrario a la accion que se le pasa para deshacerla
         * @param tipoAccion tipo de accion a revertir
         * @param id id del alumno
         * @param nombre nombre del alumno
         * @param asignatura nombre de la asignatura
         * @param aforo aforo de la asignatura por si se deshace una eliminacion
         */
        void deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura, int aforo);  
    public:

        /**
         * @brief devuelve el aforo maximo de una asignatura
         * @param nombreAsignatura nombre de la asignatura a consultar
         * @return el numero de plazas de la asignatura
         */
        int getAforo(const string& nombreAsignatura);

        /* --- Gestión de estudiantes --- */
        /**
         * @brief mete un estudiante nuevo en el sistema
         * @param id identificador del alumno
         * @param nombre nombre completo
         * @param registrar si es false guarda la accion en el historial para poder deshacerla
         */
        void altaEstudiante(int id, const string& nombre,bool registrar=false);

        /**
         * @brief borra un estudiante del sistema y lo quita de todas las asignaturas y listas de espera
         * @param id id del alumno a borrar
         * @param registrar si es false lo guarda en el historial
         */
        void bajaEstudiante(int id,bool registrar=false);

        /* --- Gestión de asignaturas --- */
        /**
         * @brief da de alta una asignatura nueva con su aforo si no existe ya
         * @param nombre nombre de la asignatura
         * @param aforo numero maximo de plazas
         * @param registrar si es false guarda la accion para deshacer
         */
        void crearAsignatura(const string& nombre, int aforo,bool registrar=false);

        /**
         * @brief borra una asignatura y desmatricula a todos los que estaban en ella
         * @param nombre nombre de la asignatura
         * @param registrar si es false lo guarda en el historial
         */
        void eliminarAsignatura(const string& nombre,bool registrar=false);

        /**
         * @brief apunta a un alumno en una asignatura o lo mete en lista de espera si esta llena
         * @param id id del estudiante
         * @param asignatura nombre de la asignatura
         * @param registrar si es false lo guarda en el historial
         */
        void matricular(int id,const string& asignatura, bool registrar=false);

        /**
         * @brief quita a un alumno de una asignatura o de su lista de espera y promociona al siguiente si hay cola
         * @param id id del estudiante
         * @param asignatura nombre de la asignatura
         * @param registrar si es false lo guarda en el historial
         */
        void desmatricular(int id, const string& asignatura, bool registrar=false);

        /**
         * @brief saca por pantalla los ids de los alumnos que estan en una asignatura
         * @param nombreAsignatura nombre de la asignatura
         */
        void listarEstudiantesMatriculados(const string& nombreAsignatura);

        /**
         * @brief devuelve cuantos alumnos hay matriculados ahora mismo en una asignatura
         * @param nombreAsignatura nombre de la asignatura
         * @return numero de matriculados
         */
        int numeroEstudiantesMatriculados(const string& nombreAsignatura);

        /**
         * @brief saca por pantalla las asignaturas en las que esta apuntado un alumno
         * @param idEstudiante id del alumno
         */
        void listarAsignaturasMatriculadas(int idEstudiante);

        /**
         * @brief muestra todos los estudiantes que hay dados de alta
         */
        void listarEstudiantes();

        /**
         * @brief muestra todas las asignaturas creadas
         */
        void listarAsignaturas();

        /**
         * @brief muestra el historial de acciones que se han hecho
         */
        void listarAcciones() const ;

        /**
         * @brief muestra los estudiantes que estan esperando plaza en una asignatura. Ademas muestra el numero de estudiantes en esta asignatura y su aforo
         * @param nombreAsignatura nombre de la asignatura
         */
        void listarEstudiantesEnListaEspera(const string& nombreAsignatura);

        /**
         * @brief deshace la ultima accion que se hizo en el sistema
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