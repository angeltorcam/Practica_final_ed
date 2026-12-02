#ifndef ASIGNATURA_H
#define ASIGNATURA_H
/**
 * @file asignatura.cpp
 * @brief Implementación de la clase Asignatura, que representa una asignatura con un
 */


#include <iostream>
#include <map>
#include <set>
#include <string>
using namespace std;

/**
 * 
 */

 class Asignatura {
    private:
        string nombre;
    public:
        /**
         * @brief Constructor de la clase Asignatura.
         * @param nombre El nombre de la asignatura.
         */
        Asignatura(const string &nombre) : nombre(nombre) {}

        /**
         * @brief Obtiene el nombre de la asignatura.
         * @return El nombre de la asignatura.
         */
        string getNombre() const { return nombre; }

        /**
         * @brief Muestra la información de la asignatura en la consola.
         */
        void mostrar() const;
        
};

#endif