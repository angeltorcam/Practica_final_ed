/**
 * @file Accion.h
 * @brief Registro de una operación que modifica el sistema, con los datos necesarios para deshacerla.
 * @author Angel Tortosa Camara, Victor Caravaca Muñoz, Nerea Lopez Roelas
 */
#ifndef ACCION_H
#define ACCION_H

#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

/** @brief Tipos de operación que se pueden deshacer. */
enum class TipoAccion {
    ALTA_ESTUDIANTE,
    BAJA_ESTUDIANTE,
    CREAR_ASIGNATURA,
    ELIMINAR_ASIGNATURA,
    MATRICULAR,        ///< Ocupó plaza directamente
    ENCOLAR,           ///< Aforo completo: entró en lista de espera
    DESMATRICULAR,
    SALIR_ESPERA,      ///< Se desmatriculó estando en lista de espera
    PROMOCIONAR        ///< Paso de lista de espera a matriculado al quedar hueco
};

/**
 * @brief Una acción secundaria deshacible. Es parte de una acción principal,
 *        y representa la consecuencia de la acción principal (p.ej. un estudiante promovido de la lista de espera a matrícula).
 */
struct Accionsecundaria {

    private:
        TipoAccion tipo;
        string descripcion;
        int id = 0;               ///< Estudiante implicado
        string nombre;            ///< Nombre del estudiante (alta/baja)
        string asignatura;        ///< Asignatura implicada
        int aforo = 0;             ///< Aforo de la asignatura (para deshacer ELIMINAR_ASIGNATURA)

    public:
        /**
         * @brief Constructor de la acción secundaria.
         * @param tipo El tipo de acción.
         * @param descripcion La descripción de la acción.
         * @param id El ID del estudiante.
         * @param nombre El nombre del estudiante.
         * @param asignatura La asignatura implicada.
         * @param aforo El aforo de la asignatura.
         */
        Accionsecundaria(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="", int aforo=0) : tipo(tipo), descripcion(descripcion), id(id), nombre(nombre), asignatura(asignatura), aforo(aforo) {}
        /**
         * @brief Obtiene el tipo de acción.
         * @return El tipo de acción.
         */
        TipoAccion getTipoAccion() const { return tipo; }
        /**
         * @brief Obtiene la descripción de la acción.
         * @return La descripción de la acción.
         */
        string getDescripcion() const { return descripcion; }
        /**
         * @brief Obtiene el ID del estudiante.
         * @return El ID del estudiante.
         */
        int getId() const { return id; }
        /**
         * @brief Obtiene el nombre del estudiante.
         * @return El nombre del estudiante.
         */
        string getNombre() const { return nombre; }
        /**
         * @brief Obtiene el nombre de la asignatura.
         * @return El nombre de la asignatura.
         */
        string getAsignatura() const { return asignatura; }
        /**
         * @brief Obtiene el aforo de la asignatura.
         * @return El aforo de la asignatura.
         */
        int getAforo() const { return aforo; }
};

/**
 * @brief Una acción deshacible. Es "atómica": incluye también las promociones desde
 *        la lista de espera que provocó (p.ej. al liberar plaza), para que deshacer
 *        devuelva el sistema EXACTAMENTE al estado anterior.
 */
class Accion {
    private:
        TipoAccion tipo;
        string descripcion;
        int id = 0;               ///< Estudiante implicado
        string nombre;            ///< Nombre del estudiante (alta/baja)
        string asignatura;        ///< Asignatura implicada
        int aforo = 0;             ///< Aforo de la asignatura (para deshacer ELIMINAR_ASIGNATURA)
        vector<Accionsecundaria> acciones;
    
    public:
        /**
         * @brief Constructor de la clase Accion.
         * @param tipo El tipo de acción.
         * @param descripcion La descripción de la acción.
         * @param id El ID del estudiante.
         * @param nombre El nombre del estudiante.
         * @param asignatura La asignatura implicada.
         * @param aforo El aforo de la asignatura.
         */
        Accion(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="", int aforo=0);
        /**
         * @brief Constructor por defecto de la clase Accion.
         */
        Accion()=default;
        /**
         * @brief Añade una acción secundaria.
         * @param accion La acción secundaria a añadir.
         */
        void anadirAccion(Accionsecundaria accion);
        /**
         * @brief Muestra la información de la acción.
         */
        void mostrar() const;
        /**
         * @brief Obtiene el tipo de acción.
         * @return El tipo de acción.
         */
        TipoAccion getTipoAccion() const { return tipo; }
        /**
         * @brief Obtiene la descripción de la acción.
         * @return La descripción de la acción.
         */
        string getDescripcion() const { return descripcion; }
        /**
         * @brief Obtiene el ID del estudiante.
         * @return El ID del estudiante.
         */
        int getId() const { return id; }
        /**
         * @brief Obtiene el nombre del estudiante.
         * @return El nombre del estudiante.
         */
        string getNombre() const { return nombre; }
        /**
         * @brief Obtiene el nombre de la asignatura.
         * @return El nombre de la asignatura.
         */
        string getAsignatura() const { return asignatura; }
        /**
         * @brief Obtiene las acciones secundarias.
         * @return Las acciones secundarias.
         */
        vector<Accionsecundaria> getAcciones() const { return acciones; }
        /**
         * @brief Obtiene el aforo de la asignatura.
         * @return El aforo de la asignatura.
         */
        int getAforo() const { return aforo; }
};

#endif