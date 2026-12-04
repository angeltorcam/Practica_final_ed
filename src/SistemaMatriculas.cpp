#include "SistemaMatriculas.h"
#include "estudiante.h"
#include "asignatura.h"


void SistemaMatriculas::altaEstudiante(int id, const string& nombre) {
    Estudiante e(id, nombre);
    bool insertado = estudiantes.insert({id, e}).second;
    if (!insertado) {
        cout << "Error: Esta clave ya tiene un estudiante asociado." << endl;
    } else {
        cout << "Estudiante dado de alta correctamente." << endl;
        acciones.push_back("Alta estudiante: " + to_string(id) + ", " + nombre);
    }
}
void SistemaMatriculas::bajaEstudiante(int id) {
    if(estudiantes.find(id) != estudiantes.end()) {
        acciones.push_back("Baja estudiante: " + to_string(id) + ", " + estudiantes.at(id).getNombre());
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
        cout << "Asignatura creada correctamente." << endl;
        acciones.push_back("Crear asignatura: " + nombre);
    }
}

void SistemaMatriculas::eliminarAsignatura(const string& nombre) {
    if(asignaturas.find(nombre) != asignaturas.end()) {
        acciones.push_back("Eliminar asignatura: " + nombre);
        asignaturas.erase(nombre);
    } else {
        cout << "Error: La asignatura no existe." << endl;
    }
}

void SistemaMatriculas::matricular(int id,const string& asignatura) {
    if(estudiantes.find(id)==estudiantes.end()){
        cout <<"El estudiante no exixte"<<endl;
    }else{
        if(asignaturas.find(asignatura) != asignaturas.end()){
            bool insertado=matriculas[asignatura].insert(id).second;
            if(insertado){
                acciones.push_back("Matricular estudiante: " + to_string(id) + " en " + asignatura);
                cout<<"Estudiante matriculado correctamente" << endl;
            }else{
                cout <<"Error al matricular al estudiante" << endl;
            }
        }else{
            cout <<"La asignatura no existe" << endl;
        }
    }

}

void SistemaMatriculas::desmatricular(int id, const string& asignatura) {
    if(estudiantes.find(id)==estudiantes.end()){
        cout <<"El estudiante no exixte"<<endl;
    }else{
        if(matriculas.find(asignatura) != matriculas.end()){
            //devuelve los numeros de elementos borrados entonces si es 1 ps es que ha borrado
            int borrado=matriculas[asignatura].erase(id);
            if(borrado>0){
                acciones.push_back("Desmatricular estudiante: " + to_string(id) + " de " + asignatura);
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
        acciones.push_back("Listar estudiantes matriculados en: " + nombreAsignatura);
        for(const int id:matriculas.at(nombreAsignatura)){
            cout << id << endl;
        }
    }else{
        cout<<"No se ha encontrado la asignatura"<<endl;
    }
}

void SistemaMatriculas::listarAsignaturasMatriculadas(int idEstudiante){
    if(estudiantes.find(idEstudiante)!=estudiantes.end()){
        acciones.push_back("Listar asignaturas matriculadas del estudiante: " + to_string(idEstudiante));
        for(const auto pair:estudiantes){
            pair.second.mostrar();
            cout<<"Asignaturas matriculadas: "<<endl;
            for(const auto pair2:matriculas){
                if(pair2.second.find(pair.second.getId())!=pair2.second.end()){
                    cout<<pair2.first<<endl;
                }
            }
        }
    }else{
        cout<<"No se ha encontrado al estudiante"<<endl;
    }
}


void SistemaMatriculas::listarEstudiantes(){
    acciones.push_back("Listar estudiantes");
    for(const auto pair:estudiantes){
        pair.second.mostrar();
    }
}
void SistemaMatriculas::listarAsignaturas(){
    acciones.push_back("Listar asignaturas");
    for(const auto pair:asignaturas){
        pair.second.mostrar();
    }
}

void SistemaMatriculas::listarAcciones() const {
    cout << "Acciones realizadas:" << endl;
    for (const auto& accion : acciones) {
        cout << accion << endl;
    }
};