#include "SistemaMatriculas.h"
#include "estudiante.h"
#include "asignatura.h"

/**
* @brief coniverte una cadena en minusculas
* @param s cadena a convertir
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
* @brief Compara dos cadenas en minusculas llamando a aMinusculas
* @param s1 Cadena a comparar
* @param s2 Cadena a comparar
*/
bool buscarEnminusculas(const string& s1, const string& s2) {
    return aMinusculas(s1) == aMinusculas(s2);
}

// Busca la clave exacta en el mapa comparando en minúsculas.
// Devuelve "" si no existe.
/**
* @brief Busca la clave exacta en el mapa comparando en minúsculas llamando a aMinusculas.
* @param asignaturas Map a iterar para comparar sus claves
* @param nombreBuscado Cadena buscada en el map
* @return Cadena vacia si no se encuentra, clave del map si se encuentra.
*/
string obtenerClaveReal(const map<string, Asignatura>& asignaturas, const string& nombreBuscado) {
    for (const auto& par : asignaturas) {
        if (buscarEnminusculas(par.first, nombreBuscado)) {
            return par.first;
        }
    }
    return "";
}
//Clases de SistemaMatriculas

int SistemaMatriculas::getAforo(const string& nombreAsignatura) {
    string claveReal = obtenerClaveReal(asignaturas, nombreAsignatura);
    if (!claveReal.empty()) {
        return aforos.at(claveReal);
    }
    return 0; // Asignatura no encontrada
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
                    //Si hay alguien que se va a promover se crea su supuesta accion
                    if(!listaEspera[pair.first].empty()){
                        int idSiguiente = listaEspera[pair.first].front();
                        Accionsecundaria accionSecundaria(Accionsecundaria(TipoAccion::PROMOCIONAR, "Estudiante promovido de la lista de espera a matrícula", idSiguiente, estudiantes.at(idSiguiente).getNombre(), pair.first));
                        accion.anadirAccion(accionSecundaria);
                    }
                    Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), pair.first);
                    accion.anadirAccion(accionSecundaria);
                }
                desmatricular(id, pair.first, true);
            }
        }

        for (auto& pair : listaEspera) {
            auto itCola = find(pair.second.begin(), pair.second.end(), id);
            if (itCola != pair.second.end()) {
                if (!registrar) {
                    Accionsecundaria accionSecundaria(TipoAccion::SALIR_ESPERA, "Estudiante eliminado de la lista de espera", id, estudiantes.at(id).getNombre(), pair.first);
                    accion.anadirAccion(accionSecundaria);
                }
                pair.second.erase(itCola);
            }
        }

        if (!registrar) {
            historialAcciones.push_back(accion);
        }
        cout << "Estudiante dado de baja correctamente." << endl;
        asignaturasPorAlumno.erase(id);
        estudiantes.erase(id);
    } else {
        cout << "Error: El estudiante no existe." << endl;
    }
}

/* --- Gestión de asignaturas --- */
void SistemaMatriculas::crearAsignatura(const string& nombre, int aforo, bool registrar) {
    if (aforo <= 0) {
        cout << "Error: El aforo no puede ser negativo." << endl;
        return;
    }
   
    if (!obtenerClaveReal(asignaturas, nombre).empty()) {
        cout << "Error: La asignatura ya existe." << endl;
        return;
    }

    Asignatura a(nombre, aforo);
    bool insertado = asignaturas.insert({nombre, a}).second;
    if (!insertado) {
        cout << "Error: La asignatura ya existe." << endl;
    } else {
        matriculas[nombre] = set<int>();
        aforos[nombre] = aforo;
        listaEspera[nombre] = deque<int>();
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
        if (!registrar) {
            Accion accion(TipoAccion::ELIMINAR_ASIGNATURA, "Asignatura eliminada", -1, "", claveReal, aforos.at(claveReal));
            for (int id : matriculas[claveReal]) {
                if (estudiantes.find(id) != estudiantes.end()) {
                    Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), claveReal, aforos.at(claveReal));
                    accion.anadirAccion(accionSecundaria);
                }
            }
            historialAcciones.push_back(accion);
        }
        for (int id : matriculas[claveReal]) {
            asignaturasPorAlumno[id]--;
        }
        matriculas.erase(claveReal);
        asignaturas.erase(claveReal);
        aforos.erase(claveReal);
        listaEspera.erase(claveReal);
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

        if (matriculas[claveReal].count(id) > 0) {
            cout << "El estudiante ya está matriculado en esta asignatura." << endl;
            return;
        }

        if (matriculas[claveReal].size() >= static_cast<size_t>(aforos[claveReal])) {
            cout << "La asignatura está llena. El estudiante será añadido a la lista de espera. " << endl;
            auto& colaEspera = listaEspera[claveReal];
            if (find(colaEspera.begin(), colaEspera.end(), id) == colaEspera.end()) {
                listaEspera[claveReal].push_back(id);
                if (!registrar) {
                    Accion accion(TipoAccion::ENCOLAR, "Estudiante añadido a la lista de espera", id, itEst->second.getNombre(), claveReal);
                    historialAcciones.push_back(accion);
                }
            } else {
                cout << "El estudiante ya está en la lista de espera." << endl;
            }

        } else {
            bool insertado = matriculas[claveReal].insert(id).second;
            if (insertado) {
                asignaturasPorAlumno[id]++; 
                if (!registrar) {
                    Accion accion(TipoAccion::MATRICULAR, "Estudiante matriculado", id, itEst->second.getNombre(), claveReal);
                    historialAcciones.push_back(accion);
                }
                itEst->second.registrarAsignatura(claveReal);
                cout << "Estudiante matriculado correctamente" << endl;
            } else {
                cout << "Error al matricular al estudiante (ya matriculado)" << endl;
            }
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
    if (claveReal.empty()) {
        cout << "La asignatura no existe" << endl;
        return;
    }

    // Quitar de la lista de espera si está allí
    auto& colaEspera = listaEspera[claveReal];
    auto itCola = find(colaEspera.begin(), colaEspera.end(), id);
    if (itCola != colaEspera.end()) {
        colaEspera.erase(itCola);
        if (!registrar) {
            Accion accion(TipoAccion::SALIR_ESPERA, "Estudiante eliminado de la lista de espera", id, itEst->second.getNombre(), claveReal);
            historialAcciones.push_back(accion);
        }
        cout << "Estudiante eliminado de la lista de espera correctamente" << endl;
        return;
    }

    // Quitar de la matrícula si está matriculado
    if (matriculas.find(claveReal) != matriculas.end()) {
        int borrado = matriculas[claveReal].erase(id);
        if (borrado > 0) {
            asignaturasPorAlumno[id]--;
            Accion accion(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, itEst->second.getNombre(), claveReal);
            cout << "Estudiante desmatriculado correctamente" << endl;

            if (!colaEspera.empty()) {
                int idSiguiente = colaEspera.front();
                colaEspera.pop_front();
                matriculas[claveReal].insert(idSiguiente);
                asignaturasPorAlumno[idSiguiente]++;
                estudiantes.at(idSiguiente).registrarAsignatura(claveReal);
                accion.anadirAccion(Accionsecundaria(TipoAccion::PROMOCIONAR, "Estudiante promovido de la lista de espera a matrícula", idSiguiente, estudiantes.at(idSiguiente).getNombre(), claveReal));
                cout << "Estudiante con ID " << idSiguiente << " promovido de la lista de espera a matrícula." << endl;
            }
            if (!registrar) {
                historialAcciones.push_back(accion);
            }
        } else {
            cout << "El estudiante no está matriculado en esa asignatura" << endl;
        }
    } else {
        cout << "La asignatura no tiene estudiantes matriculados" << endl;
    }
}

void SistemaMatriculas::listarEstudiantesMatriculados(const string& nombreAsignatura) {
    string claveReal = obtenerClaveReal(asignaturas, nombreAsignatura);
    if (!claveReal.empty() && matriculas.find(claveReal) != matriculas.end()) {
        cout << "Id de alumnos matriculados en " << claveReal << ":" << endl;
        for (const int id : matriculas.at(claveReal)) {
            cout << id << endl;
        }
        int aforo = getAforo(claveReal);
        int matriculados = numeroEstudiantesMatriculados(claveReal);
        if (aforo != 0) {
            cout << "Número de estudiantes matriculados en la asignatura " << claveReal << ": " << matriculados << "/" << aforo << endl;
        } else {
            cout << "La asignatura " << claveReal << " no existe o no tiene aforo definido." << endl;
        }
    } else {
        cout << "No se ha encontrado la asignatura" << endl;
    }
}

int SistemaMatriculas::numeroEstudiantesMatriculados(const string& nombreAsignatura) {
    string claveReal = obtenerClaveReal(asignaturas, nombreAsignatura);
    int numeroEstudiantes = 0;
    if (!claveReal.empty() && matriculas.find(claveReal) != matriculas.end()) {
        numeroEstudiantes = matriculas.at(claveReal).size();
    } else {
        return -1;
    }
    return numeroEstudiantes;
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

void SistemaMatriculas::listarEstudiantesEnListaEspera(const string& nombreAsignatura) {
    string claveReal = obtenerClaveReal(asignaturas, nombreAsignatura);
    if (!claveReal.empty()) {

        auto itCola = listaEspera.find(claveReal);
        if (itCola == listaEspera.end() || itCola->second.empty()) {
            cout << "No hay estudiantes en lista de espera para la asignatura " << claveReal << "." << endl;
            return;
        }

        cout << "IDs de estudiantes en lista de espera en la asignatura " << claveReal << ":" << endl;
        int pos = 1;
        for (const int id : itCola->second) {
            cout << pos++ << ". ID: " << id;
            if(estudiantes.find(id) != estudiantes.end()) {
                cout << " | Nombre: " << estudiantes.at(id).getNombre();
            }
            cout << endl;
        }
    } else  {
        cout << "No se ha encontrado la asignatura" << endl;
    }
}

void SistemaMatriculas::deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura, int aforo) {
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
            crearAsignatura(asignatura, aforo, true);
            break;
        case TipoAccion::MATRICULAR:
            cout << "Deshaciendo matrícula" << endl;
            desmatricular(id, asignatura, true);
            break;
        case TipoAccion::ENCOLAR: {
            cout << "Sacando de la lista de espera" << endl;
            auto& colaEspera = listaEspera[asignatura];
            auto itCola = find(colaEspera.begin(), colaEspera.end(), id);
            if (itCola != colaEspera.end()) {
                colaEspera.erase(itCola);
            }
            break;
        }
        case TipoAccion::DESMATRICULAR:
            cout << "Matriculando" << endl;
            matricular(id, asignatura, true);
            break;
        case TipoAccion::SALIR_ESPERA:
            cout << "Entrando en la lista de espera" << endl;
            listaEspera[asignatura].push_back(id);
            break;
        case TipoAccion::PROMOCIONAR:
            cout << "Volviendo a la lista de espera" << endl;
            if (matriculas[asignatura].erase(id) > 0) {
                asignaturasPorAlumno[id]--;
            }
            listaEspera[asignatura].push_front(id);
            break;
    }
}

void SistemaMatriculas::deshacerAccion() {
    if (!historialAcciones.empty()) {
        Accion ultimaAccion = historialAcciones.back();
        historialAcciones.pop_back();
        
        if (ultimaAccion.getTipoAccion() == TipoAccion::DESMATRICULAR) {
            for (const auto& s : ultimaAccion.getAcciones()) {
                deshacer(s.getTipoAccion(), s.getId(), s.getNombre(), s.getAsignatura(), s.getAforo());
            }
            deshacer(ultimaAccion.getTipoAccion(), ultimaAccion.getId(), ultimaAccion.getNombre(), ultimaAccion.getAsignatura(), ultimaAccion.getAforo());
        } else {
            deshacer(ultimaAccion.getTipoAccion(), ultimaAccion.getId(), ultimaAccion.getNombre(), ultimaAccion.getAsignatura(), ultimaAccion.getAforo());
            for (const auto& accionSecundaria : ultimaAccion.getAcciones()) {
                deshacer(accionSecundaria.getTipoAccion(), accionSecundaria.getId(), accionSecundaria.getNombre(), accionSecundaria.getAsignatura(), accionSecundaria.getAforo());
            }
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


int SistemaMatriculas::getNumeroAsignaturasMatriculadas(int idEstudiante) const {
    auto itEst = asignaturasPorAlumno.find(idEstudiante);
    if (itEst != asignaturasPorAlumno.end()) {
        return itEst->second;
    }
    return 0;
}

void SistemaMatriculas::mostrarEstadisticas() const {
    cout << "Número de estudiantes: " << estudiantes.size() << endl;
    cout << "Número de asignaturas: " << asignaturas.size() << endl;
    
    string asigPop = "ninguna";
    int maxMatriculados = 0;
    int maxAlumnos = -1;
    for (const auto& pair : matriculas) {
        int numMatriculados = pair.second.size();
        if (numMatriculados > maxMatriculados) {
            maxMatriculados = numMatriculados;
            asigPop = pair.first;
        }
    }

    cout << "Asignatura con más estudiantes matriculados: " << asigPop << " (" << maxMatriculados << " estudiantes)" << endl;
    string estPop = "ninguno";
    for (const auto& pair : estudiantes) {
        int idEstudiante = pair.first;
        int numAsig = getNumeroAsignaturasMatriculadas(idEstudiante);
        if (numAsig > maxAlumnos) {
            maxAlumnos = numAsig;
            estPop = to_string(pair.first);
        }
    }
    cout << "Estudiante con más asignaturas matriculadas: " << estPop << " (" << maxAlumnos << " asignaturas)" << endl;

    int totalMatriculas = 0;
    for ( const auto& pair : asignaturasPorAlumno) {
        totalMatriculas += pair.second;
    }   
    double media = estudiantes.empty() ? 0.0 : ((double) totalMatriculas / estudiantes.size());
    cout << "Media de asignaturas matriculadas por estudiante: " << media << endl;
}
