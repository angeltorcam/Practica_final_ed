#include "asignatura.h"

void Asignatura::mostrar() const {
    std::cout << "Nombre de la asignatura: " << nombre << std::endl;
}

istream & operator>>(istream & is, set<Asignatura> & asig) {
    string nombre, aforoTexto;
    while(getline(is, nombre, '\t') && getline(is, aforoTexto)) {
        int aforo = stoi(aforoTexto);
        asig.insert(Asignatura(nombre, aforo));
    }
    return is;
}