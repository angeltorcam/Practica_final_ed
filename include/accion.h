/**
 * @file Accion.h
 * @brief Registro de una operación que modifica el sistema, con los datos necesarios para deshacerla.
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
    CALIFICAR,
    PROMOCIONAR
};
struct Accionsecundaria {
    private:
    TipoAccion tipo;
    string descripcion;
    int id = 0;               ///< Estudiante implicado
    string nombre;            ///< Nombre del estudiante (alta/baja)
    string asignatura;        ///< Asignatura implicada
    public:
    Accionsecundaria(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="") : tipo(tipo), descripcion(descripcion), id(id), nombre(nombre), asignatura(asignatura) {}
    TipoAccion getTipoAccion() const { return tipo; }
    string getDescripcion() const { return descripcion; }
    int getId() const { return id; }
    string getNombre() const { return nombre; }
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
    Accion(TipoAccion tipo,string descripcion, int id, const string& nombre="", const string& asignatura="") ;
    Accion()=default;
    void anadirAccion(Accionsecundaria accion);
    void mostrar() const;
    TipoAccion getTipoAccion() const { return tipo; }
    string getDescripcion() const { return descripcion; }
    int getId() { return id; }
    string getNombre() const { return nombre; }
    string getAsignatura() const { return asignatura; }
    vector<Accionsecundaria> getAcciones() const { return acciones; }
};

#endif