#include "SistemaMatriculas.h"
#include "estudiante.h"
#include "asignatura.h"

/**
 * @brief funcion que sirve para pasar una cadena a minusculas con la intecion de posteriormente compararlas
 * @param  s cadena a convertir
 * @return cadena en minusculas
 */
string aMinusculas(string s) {
    // Limpia posibles '\r' o espacios al final si vienen de ficheros Windows
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) {
        s.pop_back();
    }
    for (char& c : s) {
        c = tolower(c);
    }
    return s;
}

/**
 * @brief Compara dos cadenas en minusculas.
 * @param  s1 cadena a comparar
 * @param  s2 cadena a comparar
 * @return Devuelve bool dependiendo de si las cadenas coinciden o no
 */
bool buscarEnminusculas(const string& s1, const string& s2) {
    return aMinusculas(s1) == aMinusculas(s2);
}

// Va comparando la clave a buscar en minusculas con las claevs que ya existen tambien en minusculas si coinciden devuelve la clave normal
/**
 * @brief Funcion que se encarga de ir comparando las claves asignatura en minusculas con la otra cadena para ver si coinciden
 * @param  asignaturas constante map<string, Asignatura> pasado por referencia
 * @param  nombreBuscado clave que se busca
 * @return Devuelve una cadena con la verdadera forma (es decir con sus mayusculas), si no se encuentra devuelve cadena vacia.
 */
string obtenerClaveReal(const map<string, Asignatura>& asignaturas, const string& nombreBuscado) {
    for (const auto& par : asignaturas) {
        if (buscarEnminusculas(par.first, nombreBuscado)) {
            return par.first;
        }
    }
    return "";
}

void SistemaMatriculas::altaEstudiante(int id, const string& nombre, bool registrar) {
    Estudiante e(id, nombre);
    bool insertado = estudiantes.insert({id, e}).second;
    if (!insertado) {
        cout << "Error: Esta clave ya tiene un estudiante asociado." << endl;
    } else {
        if (!registrar) {
            Accion accion(TipoAccion::ALTA_ESTUDIANTE, "Estudiante dado de alta", id, nombre);
            historialAcciones.push_back(accion);
        }
        cout << "Estudiante dado de alta correctamente." << endl;
    }
}

void SistemaMatriculas::bajaEstudiante(int id, bool registrar) {
    if (estudiantes.find(id) != estudiantes.end()) {
        Accion accion;
        if (!registrar) {
            accion = Accion(TipoAccion::BAJA_ESTUDIANTE, "Estudiante dado de baja", id, estudiantes.at(id).getNombre());
        }

        for (auto& pair : matriculas) {
            if (pair.second.find(id) != pair.second.end()) {
                if (!registrar) {
                    Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), pair.first);
                    accion.anadirAccion(accionSecundaria);
                }
                desmatricular(id, pair.first, true);
            }
        }

        if (!registrar) {
            historialAcciones.push_back(accion);
        }
        cout << "Estudiante dado de baja correctamente." << endl;
        estudiantes.erase(id);
    } else {
        cout << "Error: El estudiante no existe." << endl;
    }
}

/* --- Gestión de asignaturas --- */
void SistemaMatriculas::crearAsignatura(const string& nombre, bool registrar) {
    if (!obtenerClaveReal(asignaturas, nombre).empty()) {
        cout << "Error: La asignatura ya existe." << endl;
        return;
    }

    Asignatura a(nombre);
    bool insertado = asignaturas.insert({nombre, a}).second;
    if (!insertado) {
        cout << "Error: Al insertar la asignatura" << endl;
    } else {
        matriculas[nombre] = set<int>();
        if (!registrar) {
            Accion accion(TipoAccion::CREAR_ASIGNATURA, "Asignatura creada", -1, "", nombre);
            historialAcciones.push_back(accion);
        }
        cout << "Asignatura creada correctamente." << endl;
    }
}

void SistemaMatriculas::eliminarAsignatura(const string& nombre, bool registrar) {
    string claveReal = obtenerClaveReal(asignaturas, nombre);
    if (!claveReal.empty()) {
        //Este bucle solo simula la desmatriculacion que es necesario para las acciones pero no se llega a ejecutar la funcion porq se limpia el set
        if (!registrar) {
            Accion accion(TipoAccion::ELIMINAR_ASIGNATURA, "Asignatura eliminada", -1, "", claveReal);
            for (int id : matriculas[claveReal]) {
                if (estudiantes.find(id) != estudiantes.end()) {
                    Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), claveReal);
                    accion.anadirAccion(accionSecundaria);
                }
            }
            historialAcciones.push_back(accion);
        }
        matriculas.erase(claveReal);
        asignaturas.erase(claveReal);
        cout << "Asignatura eliminada correctamente." << endl;
    } else {
        cout << "Error: La asignatura no existe." << endl;
    }
}

void SistemaMatriculas::matricular(int id, const string& asignatura, bool registrar) {
    auto itEst = estudiantes.find(id);
    if (itEst == estudiantes.end()) {
        cout << "El estudiante no existe" << endl;
        return;
    }

    string claveReal = obtenerClaveReal(asignaturas, asignatura);
    if (!claveReal.empty()) {
        bool insertado = matriculas[claveReal].insert(id).second;
        if (insertado) {
            if (!registrar) {
                Accion accion(TipoAccion::MATRICULAR, "Estudiante matriculado", id, itEst->second.getNombre(), claveReal);
                historialAcciones.push_back(accion);
            }
            itEst->second.registrarAsignatura(claveReal);
            cout << "Estudiante matriculado correctamente" << endl;
        } else {
            cout << "Error al matricular al estudiante (ya matriculado)" << endl;
        }
    } else {
        cout << "La asignatura no existe" << endl;
    }
}

void SistemaMatriculas::desmatricular(int id, const string& asignatura, bool registrar) {
    auto itEst = estudiantes.find(id);
    if (itEst == estudiantes.end()) {
        cout << "El estudiante no existe" << endl;
        return;
    }

    string claveReal = obtenerClaveReal(asignaturas, asignatura);
    if (!claveReal.empty() && matriculas.find(claveReal) != matriculas.end()) {
        int borrado = matriculas[claveReal].erase(id);
        if (borrado > 0) {
            if (!registrar) {
                Accion accion(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, itEst->second.getNombre(), claveReal);
                historialAcciones.push_back(accion);
            }
            cout << "Estudiante desmatriculado correctamente" << endl;
        } else {
            cout << "Error al desmatricular al estudiante" << endl;
        }
    } else {
        cout << "La asignatura no existe" << endl;
    }
}

void SistemaMatriculas::listarEstudiantesMatriculados(const string& nombreAsignatura) {
    string claveReal = obtenerClaveReal(asignaturas, nombreAsignatura);
    if (!claveReal.empty() && matriculas.find(claveReal) != matriculas.end()) {
        cout << "Id de alumnos matriculados en " << claveReal << ":" << endl;
        for (const int id : matriculas.at(claveReal)) {
            cout << id << endl;
        }
    } else {
        cout << "No se ha encontrado la asignatura" << endl;
    }
}

void SistemaMatriculas::listarAsignaturasMatriculadas(int idEstudiante) {
    auto est = estudiantes.find(idEstudiante);
    if (est != estudiantes.end()) {
        est->second.mostrar();
        cout << "Asignaturas matriculadas: " << endl;
        for (const auto& pair2 : matriculas) {
            if (pair2.second.find(est->second.getId()) != pair2.second.end()) {
                cout << pair2.first << endl;
            }
        }
    } else {
        cout << "No se ha encontrado al estudiante" << endl;
    }
}

void SistemaMatriculas::listarEstudiantes() {
    for (const auto& pair : estudiantes) {
        pair.second.mostrar();
    }
}

void SistemaMatriculas::listarAsignaturas() {
    for (const auto& pair : asignaturas) {
        pair.second.mostrar();
    }
}

void SistemaMatriculas::listarAcciones() const {
    cout << "Acciones realizadas:" << endl;
    for (const auto& accion : historialAcciones) {
        accion.mostrar();
    }
}

void SistemaMatriculas::deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura) {
    cout << "Deshaciendo acciones del tipo: ";
    switch (tipoAccion) {
        case TipoAccion::ALTA_ESTUDIANTE:
            cout << "Dando de baja" << endl;
            bajaEstudiante(id, true);
            break;
        case TipoAccion::BAJA_ESTUDIANTE:
            cout << "dando de alta" << endl;
            altaEstudiante(id, nombre, true);
            break;
        case TipoAccion::CREAR_ASIGNATURA:
            cout << "Borrando asignatura" << endl;
            eliminarAsignatura(asignatura, true);
            break;
        case TipoAccion::ELIMINAR_ASIGNATURA:
            cout << "Creando asignatura" << endl;
            crearAsignatura(asignatura, true);
            break;
        case TipoAccion::MATRICULAR:
            cout << "Deshaciendo matrícula" << endl;
            desmatricular(id, asignatura, true);
            break;
        case TipoAccion::ENCOLAR:
            cout << "ENCOLAR" << endl;
            break;
        case TipoAccion::DESMATRICULAR:
            cout << "Matriculando" << endl;
            matricular(id, asignatura, true);
            break;
        case TipoAccion::SALIR_ESPERA:
            cout << "SALIR_ESPERA" << endl;
            break;
        case TipoAccion::CALIFICAR:
            cout << "CALIFICAR" << endl;
            break;
    }
}

void SistemaMatriculas::deshacerAccion() {
    if (!historialAcciones.empty()) {
        Accion ultimaAccion = historialAcciones.back();
        historialAcciones.pop_back();
        deshacer(ultimaAccion.getTipoAccion(), ultimaAccion.getId(), ultimaAccion.getNombre(), ultimaAccion.getAsignatura());
        for (const auto& accionSecundaria : ultimaAccion.getAcciones()) {
            deshacer(accionSecundaria.getTipoAccion(), accionSecundaria.getId(), accionSecundaria.getNombre(), accionSecundaria.getAsignatura());
        }
        cout << "Acción deshecha correctamente." << endl;
    } else {
        cout << "No hay acciones para deshacer." << endl;
    }
}

list<string> SistemaMatriculas::obtenerExpediente(int id) const {
    list<string> expediente;
    auto it = estudiantes.find(id);
    if (it != estudiantes.end()) {
        expediente.push_back("ID: " + to_string(it->second.getId()));
        expediente.push_back("Nombre: " + it->second.getNombre());
        expediente.push_back("Asignaturas matriculadas historicamente:");
        for (const auto& asig : it->second.getHistorial()) {
            expediente.push_back(" - " + asig);
        }
    } else {
        expediente.push_back("Error: El estudiante no existe.");
    }
    return expediente;
}

void SistemaMatriculas::mostrarExpediente(int id) const {
    list<string> expediente = obtenerExpediente(id);
    for (const auto& linea : expediente) {
        cout << linea << endl;
    }
}