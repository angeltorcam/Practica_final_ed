#include "accion.h"


Accion::Accion(TipoAccion tipo,string descripcion, int id, const string& nombre, const string& asignatura, int aforo) : tipo(tipo), descripcion(descripcion), id(id), nombre(nombre), asignatura(asignatura), aforo(aforo), acciones() {}

void Accion::anadirAccion(Accionsecundaria accion) {
    acciones.push_back(accion);
}
void Accion::mostrar() const {
    auto imprimirDetalle = [](const std::string& etiqueta, const std::string& desc, int idEst, const std::string& nom, const std::string& asig) {
        std::cout << etiqueta << ": " << desc;
        if (idEst != -1) {
            std::cout << " | ID: " << idEst;
        }
        if (!nom.empty()) {
            std::cout << " | Nombre: " << nom;
        }
        if (!asig.empty()) {
            std::cout << " | Asignatura: " << asig;
        }
        std::cout << '\n';
    };

    imprimirDetalle("Acción", descripcion, id, nombre, asignatura);

    if (!acciones.empty()) {
        std::cout << "  └─ Acciones secundarias:\n";
        for (const auto& sec : acciones) {
            imprimirDetalle("     • Acción", sec.getDescripcion(), sec.getId(), sec.getNombre(), sec.getAsignatura());
        }
    }
}



