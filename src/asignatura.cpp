#include "asignatura.h"

void Asignatura::mostrar() const {
    std::cout << "Nombre de la asignatura: " << nombre << std::endl;
}

istream & operator>>(istream & is, set<Asignatura> & asig) {
    string nombre;
    while(getline(is, nombre)) {
        asig.insert(Asignatura(nombre));
    }
    return is;
}