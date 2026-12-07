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
    CALIFICAR
};

/**
 * @brief guarda una accion secundaria que pasa por culpa de otra (como desmatricular al dar de baja)
 */
struct Accionsecundaria {
    private:
    TipoAccion tipo;
    string descripcion;
    int id = 0;               ///< Estudiante implicado
    string nombre;            ///< Nombre del estudiante (alta/baja)
    string asignatura;        ///< Asignatura implicada
    public:
    /**
     * @brief constructor de accion secundaria
     * @param tipo tipo de accion
     * @param descripcion texto explicando que paso
     * @param id id del alumno
     * @param nombre nombre del alumno si hace falta
     * @param asignatura nombre de la asignatura si hace falta
     */
    Accionsecundaria(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="") : tipo(tipo), descripcion(descripcion), id(id), nombre(nombre), asignatura(asignatura) {}
    /** @brief devuelve el tipo de accion @return el tipo */
    TipoAccion getTipoAccion() const { return tipo; }
    /** @brief devuelve la descripcion @return string con la descripcion */
    string getDescripcion() const { return descripcion; }
    /** @brief devuelve el id del estudiante @return id */
    int getId() const { return id; }
    /** @brief devuelve el nombre @return nombre del alumno */
    string getNombre() const { return nombre; }
    /** @brief devuelve la asignatura @return nombre de la asignatura */
    string getAsignatura() const { return asignatura; }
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
    vector<Accionsecundaria> acciones;
    
    public:
    /**
     * @brief constructor de la clase accion
     * @param tipo que tipo de accion se hizo
     * @param descripcion descripcion de lo que hace
     * @param id id del estudiante implicado
     * @param nombre nombre del estudiante
     * @param asignatura nombre de la asignatura
     */
    Accion(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="") ;
    /** @brief constructor por defecto */
    Accion()=default;
    /**
     * @brief mete una accion secundaria al vector de acciones
     * @param accion la accion secundaria a guardar
     */
    void anadirAccion(Accionsecundaria accion);
    /** @brief imprime por pantalla los datos de la accion */
    void mostrar() const;
    /** @brief devuelve el tipo de accion @return tipo */
    TipoAccion getTipoAccion() const { return tipo; }
    /** @brief devuelve la descripcion @return descripcion */
    string getDescripcion() const { return descripcion; }
    /** @brief devuelve el id @return id del alumno */
    int getId() const { return id; }
    /** @brief devuelve el nombre @return nombre */
    string getNombre() const { return nombre; }
    /** @brief devuelve la asignatura @return asignatura */
    string getAsignatura() const { return asignatura; }
    /** @brief devuelve todas las acciones secundarias @return vector con las acciones */
    vector<Accionsecundaria> getAcciones() const { return acciones; }
};

#endif