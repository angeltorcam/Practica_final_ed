#include "asignatura.h"

void Asignatura::mostrar() const {
    std::cout << "Nombre de la asignatura: " << nombre << std::endl;
}

istream & operator>>(istream & is, set<Asignatura> & asig) {
    string nombre, aforoTexto;
    while(getline(is, nombre, '\t') && getline(is, aforoTexto)) {
        if (!nombre.empty() && nombre.back() == '\r') nombre.pop_back();
        try {
            int aforo = stoi(aforoTexto);
            asig.insert(Asignatura(nombre, aforo));
        } catch (const std::exception& e) {
            cout << "Linea invalida (aforo no numerico) " << endl;
        }
    }
    return is;
}