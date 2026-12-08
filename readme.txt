USO DE LLM(Victor):
    -Por ahora he usado la IA para que me diga los comandos basicos de doxygen, para empezar a documentar el proyecto
    -Tambien la he usado para ver que estructura era mejor para el expediente y para ver un poco la logica y que no se añadieran mas de una vez la misma asignatura
    -Para el uso del unordenered map y de la logica de mostrar estadisticas, y en el getNumeroAsignaturasMatriculadas para entender por que era asignaturasPorAlumnno.find y no estudiantes.find
    -Para optimizar al maximo las partes del proyecto que he desempeñado
    -Para resolver problemas al compilar, ya sean fallos leves de sintaxis como escribir secodn en vez de second o fallos mas graves de problemas con el tipo de algunos return
    -Para ayudarme a hacer las pruebas y hacer los data.txt

USO DE LLM(Angel)
    -Yo me encargado de la clase sistemaMatriculas y de la clase acciones a si como parte de la documentacion y depurar y arreglar algunos fallos.
    -He usado IA para algunas funciones como obtenerClaveReal y de ayuda para otras pero no para hacer funciones completas, tambien la he usado para la documentacion el analisis de eficiencia y rematar el make.
    -He de aclarar que la clase sistemaMatriculas no la he hecho yo entera si habia algun metodo o atributo que mis compañeros han tenido que implementar para el desarrollo de su parte en estos archivos lo han hecho ellos.

Justificacion(Victor):
    -Para mantener complejidad he intentado evitar bucles anidados en las estructuras map y set manteniendo eficiencia.
        Luego para las estadisticas en unordenered map he usado esa estrucutura para que la eficiencia al buscar sea de O(1) usando la tabla hash
    -He usado en cualquier metodo que lo requiera las estructuras STL, como por ejemplo en la clase estudiante en el metodo de el expediente para evitar depencias circulares con la clase Asignatura.
    -En mi caso, como referencias para encontrar solucion a los fallos que he ido encontrando puedo poner las diapositivas y el material de la asignatura en prado, el eso de LLM, en especifico Antigravity y Gemini, y la ayuda entre compañeros para conceptos que no entendia

Auditoria de Bugs(Todos):
    -Ahora mismo con la version final del proyecto no hemos descuvierto ningun bug, pero si podemos asegurar la inexistencia de bugs criticos que interrumpan el correcto funcionamiento del proyecto,
        ya que hemos dedicado tiempo a ejecutarlo con ordenes sin sentido y que lo podrian hacer malfuncionar para asi poder cambiar cualquier cosa que fallara antes de tenerlo finalizado.

Autoria(Todos):
    -Victor
        -Yo me he dedicado a crear desde 0 las clases estudiante y asignatura, en las que implemente los metodos principales, y me encargue de documentarlos y dejar listo tanto su .cpp como su .h, y luego mis compañeros han añandido otros metodos necesarios.
        -Luego he implementado en la clase sistemaMatriculas los metodos de expediente y estatisticas, y otros que imprimen por pantalla su resultado delegando su responsabilidad en los metodos anteriormente nombrados
        -Por ultimo me he encargado de comprobar el correcto funcionamiento de mis implementaciones sin afectar al trabajo de mis compañeros y de comprobar que posibles fallos podia tener el main.
