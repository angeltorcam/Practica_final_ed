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
 * @brief guarda una accion secundaria que pasa por culpa de otra (como desmatricular al dar de baja o promocionar desde espera)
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
     * @brief constructor de accion secundaria
     * @param tipo tipo de accion
     * @param descripcion texto explicando que paso
     * @param id id del alumno
     * @param nombre nombre del alumno si hace falta
     * @param asignatura nombre de la asignatura si hace falta
     * @param aforo aforo que tenia la asignatura por si hay que restaurarla
     */
    Accionsecundaria(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="", int aforo=0) : tipo(tipo), descripcion(descripcion), id(id), nombre(nombre), asignatura(asignatura), aforo(aforo) {}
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
    /** @brief devuelve el aforo guardado @return entero con el aforo */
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
     * @brief constructor de la clase accion
     * @param tipo que tipo de accion se hizo
     * @param descripcion descripcion de lo que hace
     * @param id id del estudiante implicado
     * @param nombre nombre del estudiante
     * @param asignatura nombre de la asignatura
     * @param aforo aforo de la asignatura
     */
    Accion(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="", int aforo=0) ;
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
    /** @brief devuelve el aforo guardado @return entero con el aforo */
    int getAforo() const { return aforo; }
};

#endif