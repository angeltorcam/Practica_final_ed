#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

/**
 * @file estudiante.h
 * @brief Definición de la clase Estudiante, que representa a un estudiante con un ID y un nombre.
 * @author Victor Caravaca Muñoz, Angel Tortosa Camara, Nerea Lopez Roelas
 * @date 2024-06-10
 */

#include <iostream> 
#include <string>
#include <map>
#include <list>
#include <set>
using namespace std;

/**
 * @class Estudiante
 * @brief Clase que representa a un estudiante con un ID y un nombre.
 * Permite obtener el ID y el nombre del estudiante, así como mostrar su información.
 */
class Estudiante {
    private:
        int id;
        string nombre;
        list<string> historial;
    public:
        /**
         * @brief Constructor de la clase Estudiante.
         * @param id El ID del estudiante.
         * @param nombre El nombre del estudiante.
         */
        Estudiante(int id, const string &nombre) : id(id), nombre(nombre) {}

        /**
         * @brief Obtiene el ID del estudiante.
         * @return El ID del estudiante.
         */
        int getId() const { return id; }

        /**
         * @brief Obtiene el nombre del estudiante.
         * @return El nombre del estudiante.
         */
        string getNombre() const { return nombre;}

        /**
         * @brief Muestra la información del estudiante en la consola.
         */
        void mostrar() const;
        
        /**
         * @brief Ordena los estudiantes por ID.
         * @param otro El otro estudiante con el que comparar.
         * @return true si el ID del estudiante es menor que el del otro, false en caso contrario.
         */
        bool operator<(const Estudiante& otro) const { return id < otro.id; }

        /**
         * @brief Operador de entrada para leer estudiantes desde un flujo.
         * @param is El flujo de entrada.
         * @param est El conjunto de estudiantes.
         * @return El flujo de entrada.
         */
        friend istream & operator>>(istream & is, set<Estudiante> & est);

        /**
         * @brief Registra una asignatura para el historial del estudiante.
         * @param asignatura La asignatura a registrar.
         */
        void registrarAsignatura(const string &asignatura);

        /**
         * @brief Obtiene el historial del estudiante.
         * @return El historial del estudiante.
         */
        const list<string> & getHistorial() const { return historial; }
};

#endif