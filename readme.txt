USO DE LLM(Víctor):
    -Por ahora he usado la IA para que me diga los comandos básicos de doxygen, para empezar a documentar el proyecto
    -También la he usado para ver qué estructura era mejor para el expediente y para ver un poco la lógica y que no se añadieran más de una vez la misma asignatura
    -Para el uso del unordered_map y de la lógica de mostrar estadísticas, y en el getNumeroAsignaturasMatriculadas para entender por qué era asignaturasPorAlumno.find y no estudiantes.find
    -Para optimizar al máximo las partes del proyecto que he desempeñado
    -Para resolver problemas al compilar, ya sean fallos leves de sintaxis como escribir secodn en vez de second o fallos más graves de problemas con el tipo de algunos return
    -Para ayudarme a hacer las pruebas y hacer los data.txt
    -Para resolver de un tiron todos los fallos sintacticos del readme

USO DE LLM(Ángel)
    -Yo me he encargado de la clase sistemaMatriculas y de la clase acciones así como parte de la documentación y depurar y arreglar algunos fallos.
    -He usado IA para algunas funciones como obtenerClaveReal y de ayuda para otras pero no para hacer funciones completas, también la he usado para la documentación, el análisis de eficiencia y rematar el make.
    -He de aclarar que la clase sistemaMatriculas no la he hecho yo entera; si había algún método o atributo que mis compañeros han tenido que implementar para el desarrollo de su parte en estos archivos lo han hecho ellos.

USO DE LMM(Nerea):
    -Principalmente lo he usado para dudas, pero sin pedir que me resuelva nada.
    -Un método con el que me ayudado de la IA ha sido el de leerEntero, para poder leer IDs... por la terminal.
    -También para errores, como fue en el operador>> por haber llamado a dos variables iguales...
    -Y una cosa que me comentó que yo no tuve en cuenta, fue que en deshacer acción primero se dehace la accion principal y despues las secundarias, excepto en la acción DESMATRICULAR que funciona de manera contraria.
        Ya que cuando se desmatricula a una persona y deja una plaza libre en la cual entra otra, la funcion deshacerAccion en este caso, primero debe hacer la secundaria (sacar a la 'otra' persona y volver a meterla en la lista de espera) y luego la principal (volver a matricular a la primera persona que ya estaba).

Justificación(Víctor):
    -Para mantener complejidad he intentado evitar bucles anidados en las estructuras map y set manteniendo eficiencia.
        Luego para las estadísticas en unordered_map he usado esa estructura para que la eficiencia al buscar sea de O(1) usando la tabla hash
    -He usado en cualquier método que lo requiera las estructuras STL, como por ejemplo en la clase estudiante en el método del expediente para evitar dependencias circulares con la clase Asignatura.
    -En mi caso, como referencias para encontrar solución a los fallos que he ido encontrando puedo poner las diapositivas y el material de la asignatura en prado, el uso de LLM, en específico Antigravity y Gemini, y la ayuda entre compañeros para conceptos que no entendía

Auditoría de Bugs(Todos):
    -Ahora mismo con la versión final del proyecto no hemos descubierto ningún bug, pero sí podemos asegurar la inexistencia de bugs críticos que interrumpan el correcto funcionamiento del proyecto,
        ya que hemos dedicado tiempo a ejecutarlo con órdenes sin sentido y que lo podrían hacer mal funcionar para así poder cambiar cualquier cosa que fallara antes de tenerlo finalizado.

Autoría(Todos):
    -Víctor
        -Yo me he dedicado a crear desde 0 las clases estudiante y asignatura, en las que implementé los métodos principales, y me encargué de documentarlos y dejar listo tanto su .cpp como su .h, y luego mis compañeros han añadido otros métodos necesarios.
        -Luego he implementado en la clase sistemaMatriculas los métodos de expediente y estadísticas, y otros que imprimen por pantalla su resultado delegando su responsabilidad en los métodos anteriormente nombrados
        -Por último me he encargado de comprobar el correcto funcionamiento de mis implementaciones sin afectar al trabajo de mis compañeros y de comprobar qué posibles fallos podía tener el main.
    -Nerea
        -Yo he realizado la parte de aforo de las asignaturas, donde los estudiantes entran en lista de espera si ésta está llena.
        -La parte del main también, aunque mis compañeros han ido añadiendo sus partes o mejorando algo que ya había puesto.
        -Parte de la documentación.