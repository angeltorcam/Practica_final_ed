#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H



/**
 * @file estudiante.h
 * @brief Definición de la clase Estudiante, que representa a un estudiante con un ID y un nombre.
 * @author Victor
 * @date 2024-06-10
 */

#include <iostream> 
#include <string>
#include <map>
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

};

#endif  