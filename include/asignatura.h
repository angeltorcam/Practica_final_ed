#ifndef ASIGNATURA_H
#define ASIGNATURA_H
/**
 * @file asignatura.h
 * @brief Implementación de la clase Asignatura, que representa una asignatura con un nombre y aforo
 * @author Angel Tortosa Camara, Victor Caravaca Muñoz, Nerea Lopez Roelas
 */

#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <string>
using namespace std;

/**
 * @class Asignatura
 * @brief representa una asignatura del sistema con su nombre y limite de plazas
 */
 class Asignatura {
    private:
        string nombre;
        int aforo = 0;
    public:
        /**
         * @brief Constructor de la clase Asignatura.
         * @param nombre El nombre de la asignatura.
         * @param aforo El aforo de la asignatura.
         */
        Asignatura(const string &nombre, int aforo) : nombre(nombre), aforo(aforo) {}

        /**
         * @brief Obtiene el nombre de la asignatura.
         * @return El nombre de la asignatura.
         */
        string getNombre() const { return nombre; }

        /**
         * @brief Obtiene el aforo de la asignatura.
         * @return El aforo de la asignatura.
         */
        int getAforo() const { return aforo; }

        /**
         * @brief Muestra la información de la asignatura en la consola.
         */
        void mostrar() const;

        /** 
         * @brief Ordena las asignaturas alfabéticamente por nombre.  
         * @param otra la otra asignatura con la que comparar
         * @return true si va antes alfabeticamente
         */
        bool operator<(const Asignatura& otra) const { return nombre < otra.nombre; }

        /**
         * @brief Operador de entrada para leer asignaturas desde un flujo.
         * @param is El flujo de entrada.
         * @param asig El conjunto de asignaturas.
         * @return El flujo de entrada.
         */
        friend istream & operator>>(istream & is, set<Asignatura> & asig);
        
};

#endif