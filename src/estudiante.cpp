#include "estudiante.h"

void Estudiante::mostrar() const {
    std::cout << "ID: " << id << ", Nombre: " << nombre << std::endl;
}

istream & operator>>(istream & is, set<Estudiante> & est) {
    string id, nombre;
    while (getline(is, id, '\t') && getline(is, nombre)) {
        if (!nombre.empty() && nombre.back() == '\r') {
            nombre.pop_back();
        }
        try {
            int id_int = stoi(id);
            est.insert(Estudiante(id_int, nombre));
        } catch (const std::exception& e) {
            cout << "Linea invalida (id no numerico) " << endl;
        }
    }
    return is;
}

void Estudiante::registrarAsignatura(const string& nombreAsignatura) {
    for ( const auto& asignatura : historial) {
        if (asignatura == nombreAsignatura) {
            return; 
        }
    }
    historial.push_back(nombreAsignatura);
}

