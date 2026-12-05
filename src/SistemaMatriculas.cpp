#include "SistemaMatriculas.h"
#include "estudiante.h"
#include "asignatura.h"


void SistemaMatriculas::altaEstudiante(int id, const string& nombre) {
    Estudiante e(id, nombre);
    bool insertado = estudiantes.insert({id, e}).second;
    if (!insertado) {
        cout << "Error: Esta clave ya tiene un estudiante asociado." << endl;
    } else {
        Accion accion(TipoAccion::ALTA_ESTUDIANTE, "Estudiante dado de alta", id, nombre);
        cout << "Estudiante dado de alta correctamente." << endl;
        historialAcciones.push_back(accion);
    }
}
void SistemaMatriculas::bajaEstudiante(int id) {
    if(estudiantes.find(id) != estudiantes.end()) {

        Accion accion(TipoAccion::BAJA_ESTUDIANTE, "Estudiante dado de baja", id, estudiantes.at(id).getNombre());
        for (auto& pair : matriculas) {
            if(pair.second.find(id) != pair.second.end()) {
                Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), pair.first);
                accion.anadirAccion(accionSecundaria);
                desmatricular(id, pair.first, true);
            }
        }
        historialAcciones.push_back(accion);
        cout << "Estudiante dado de baja correctamente." << endl;
        estudiantes.erase(id);
    } else {
        cout << "Error: El estudiante no existe." << endl;
    }

}

/* --- Gestión de asignaturas --- */
void SistemaMatriculas::crearAsignatura(const string& nombre) {
    Asignatura a(nombre);
    bool insertado = asignaturas.insert({nombre, a}).second;
    if (!insertado) {
        cout << "Error: La asignatura ya existe." << endl;
    }else{
        matriculas[nombre] = set<int>(); // Inicializa el conjunto de estudiantes matriculados para la nueva asignatura
        Accion accion(TipoAccion::CREAR_ASIGNATURA, "Asignatura creada", -1, "", nombre);
        cout << "Asignatura creada correctamente." << endl;
        historialAcciones.push_back(accion);
    }
}

void SistemaMatriculas::eliminarAsignatura(const string& nombre) {
    if(asignaturas.find(nombre) != asignaturas.end()) {
        Accion accion(TipoAccion::ELIMINAR_ASIGNATURA, "Asignatura eliminada", -1, "", nombre);
        for (int id : matriculas[nombre]) {
            Accionsecundaria accionSecundaria(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), nombre);
            accion.anadirAccion(accionSecundaria);
        }
        matriculas.erase(nombre);
        asignaturas.erase(nombre);
        historialAcciones.push_back(accion);
        cout << "Asignatura eliminada correctamente." << endl;
    } else {
        cout << "Error: La asignatura no existe." << endl;
    }
}

void SistemaMatriculas::matricular(int id,const string& asignatura , bool desdefuera) {
    if(estudiantes.find(id)==estudiantes.end()){
        cout <<"El estudiante no exixte"<<endl;
    }else{
        if(asignaturas.find(asignatura) != asignaturas.end()){
            bool insertado=matriculas[asignatura].insert(id).second;
            if(insertado){
                if(!desdefuera){
                    Accion accion(TipoAccion::MATRICULAR, "Estudiante matriculado", id, estudiantes.at(id).getNombre(), asignatura);
                    historialAcciones.push_back(accion);
                }
                cout<<"Estudiante matriculado correctamente" << endl;
            }else{
                cout <<"Error al matricular al estudiante" << endl;
            }
        }else{
            cout <<"La asignatura no existe" << endl;
        }
    }

}

void SistemaMatriculas::desmatricular(int id, const string& asignatura, bool desdefuera) {
    if(estudiantes.find(id)==estudiantes.end()){
        cout <<"El estudiante no exixte"<<endl;
    }else{
        if(matriculas.find(asignatura) != matriculas.end()){
            //devuelve los numeros de elementos borrados entonces si es 1 ps es que ha borrado
            int borrado=matriculas[asignatura].erase(id);
            if(borrado>0){
                if(!desdefuera){
                    Accion accion(TipoAccion::DESMATRICULAR, "Estudiante desmatriculado", id, estudiantes.at(id).getNombre(), asignatura);
                    historialAcciones.push_back(accion);
                }
                cout<<"Estudiante desmatriculado correctamente" << endl;
            }else{
                cout <<"Error al desmatricular al estudiante" << endl;
            }
        }else{
            cout <<"La asignatura no existe" << endl;
        }
    }
}

void SistemaMatriculas::listarEstudiantesMatriculados(const string& nombreAsignatura){
    if(matriculas.find(nombreAsignatura)!=matriculas.end()){
        cout<<"Id de alumnos matriculados en "<<nombreAsignatura<< ":"<<endl;
        for(const int id:matriculas.at(nombreAsignatura)){
            cout << id << endl;
        }
    }else{
        cout<<"No se ha encontrado la asignatura"<<endl;
    }
}

void SistemaMatriculas::listarAsignaturasMatriculadas(int idEstudiante){
    auto est = estudiantes.find(idEstudiante);
    if(est!=estudiantes.end()){
            est->second.mostrar();
            cout<<"Asignaturas matriculadas: "<<endl;
            for(const auto & pair2:matriculas){
                if(pair2.second.find(est->second.getId())!=pair2.second.end()){
                    cout<<pair2.first<<endl;
                }
            }
    }else{
        cout<<"No se ha encontrado al estudiante"<<endl;
    }
}


void SistemaMatriculas::listarEstudiantes(){
    for(const auto & pair:estudiantes){
        pair.second.mostrar();
    }
}
void SistemaMatriculas::listarAsignaturas(){
    for(const auto & pair:asignaturas){
        pair.second.mostrar();
    }
}

void SistemaMatriculas::listarAcciones() const {
    cout << "Acciones realizadas:" << endl;
    for (const auto & accion : historialAcciones) {
        accion.mostrar();  
    }
};

void SistemaMatriculas::deshacer(TipoAccion tipoAccion, int id, const string& nombre, const string& asignatura) {
    cout << "Deshaciendo acciones del tipo: ";
    switch (tipoAccion) {
        case TipoAccion::ALTA_ESTUDIANTE:
            cout << "Dando de baja" << endl;
            bajaEstudiante(id);
            break;
        case TipoAccion::BAJA_ESTUDIANTE:
            cout << "dando de alta" << endl;
            altaEstudiante(id, nombre);
            break;
        case TipoAccion::CREAR_ASIGNATURA:
            cout << "Borrando asignatura" << endl;
            eliminarAsignatura(asignatura);
            break;
        case TipoAccion::ELIMINAR_ASIGNATURA:
            cout << "Creando asignatura" << endl;
            crearAsignatura(asignatura);
            break;
        case TipoAccion::MATRICULAR:
            cout << "Deshaciendo matrícula" << endl;
            desmatricular(id, asignatura);
            break;
        case TipoAccion::ENCOLAR:
            cout << "ENCOLAR" << endl;
            break;
        case TipoAccion::DESMATRICULAR:
            cout << "Matriculando" << endl;
            matricular(id, asignatura);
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