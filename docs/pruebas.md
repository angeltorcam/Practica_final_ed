# Batería de Pruebas del Sistema de Matrículas

## 1. Duplicidad de matrícula (Obligatorio)
- **Acción:** Matricular al estudiante con ID `1` dos veces seguidas en `ED`.
- **Resultado esperado:** El sistema detecta que ya está inscrito y rechaza la segunda matrícula sin duplicar el registro.
- **Salida obtenida:**
  
Elija una opción: 9
Ingrese el ID del estudiante: 1
Ingrese el nombre de la asignatura: ED
El estudiante ya está matriculado en esta asignatura.

Pulsa Enter para continuar...

## 2. Control de aforo y lista de espera
- **Acción:** Matricular en `ED` (aforo 3) a los estudiantes `1`, `2`, `3` y `4`.
- **Resultado esperado:** Los estudiantes `1`, `2` y `3` entran en `ED`; el estudiante `4` entra en la lista de espera y su contador en estadísticas sigue en `1`.
- **Salida obtenida:**
  Elija una opción: 9
Ingrese el ID del estudiante: 4
Ingrese el nombre de la asignatura: ED
La asignatura está llena. El estudiante será añadido a la lista de espera. 

Pulsa Enter para continuar...

Elija una opción: 3
Ingrese el nombre de la asignatura: ed
Id de alumnos matriculados en ED:
1
2
3
Número de estudiantes matriculados en la asignatura ED: 3/3

Pulsa Enter para continuar...

Elija una opción: 4
Ingrese el ID del estudiante: 4
ID: 4, Nombre: Estudiante_4 Apellido_4
Asignaturas matriculadas: 
Inteligencia Artificial

Pulsa Enter para continuar...

## 3. Desmatriculación con promoción automática y estadísticas
- **Acción:** Desmatricular al estudiante `1` de `ED` y consultar el expediente del estudiante `4` junto con las estadísticas.
- **Resultado esperado:** El estudiante `4` promociona automáticamente a `ED`, aparece `ED` en su expediente y su contador sube a `2`.
- **Salida obtenida:**
  Elija una opción: 10
Ingrese el ID del estudiante: 1
Ingrese el nombre de la asignatura: ED
Estudiante desmatriculado correctamente
Estudiante con ID 4 promovido de la lista de espera a matrícula.

Pulsa Enter para continuar...

Elija una opción: 4
Ingrese el ID del estudiante: 4
ID: 4, Nombre: Estudiante_4 Apellido_4
Asignaturas matriculadas: 
ED
Inteligencia Artificial

Pulsa Enter para continuar...


## 4. Deshacer última acción (`deshacerAccion`)
- **Acción:** Ejecutar la opción de deshacer justo después de la promoción anterior.
- **Resultado esperado:** El estudiante `4` vuelve al principio de la lista de espera, el `1` vuelve a estar matriculado en `ED` y el contador de `4` baja a `1`.
- **Salida obtenida:**
  Elija una opción: 15
Deshaciendo acciones del tipo: Volviendo a la lista de espera
Deshaciendo acciones del tipo: Matriculando
Estudiante matriculado correctamente
Acción deshecha correctamente.

Pulsa Enter para continuar...

Elija una opción: 4
Ingrese el ID del estudiante: 4
ID: 4, Nombre: Estudiante_4 Apellido_4
Asignaturas matriculadas: 
Inteligencia Artificial

Pulsa Enter para continuar...

## 5. Baja de estudiante en cascada (Obligatorio)
- **Acción:** Dar de baja al estudiante `2` teniendo matrículas activas en varias asignaturas.
- **Resultado esperado:** Se elimina de `estudiantes`, de todas sus asignaturas en `matriculas` y de `asignaturasPorAlumno` sin dejar registros fantasma.
- **Salida obtenida:**
  Elija una opción: 6
Ingrese el ID del estudiante: 2
Estudiante desmatriculado correctamente
Estudiante con ID 4 promovido de la lista de espera a matrícula.
Estudiante desmatriculado correctamente
Estudiante desmatriculado correctamente
Estudiante dado de baja correctamente.

Pulsa Enter para continuar...

Elija una opción: 3
Ingrese el nombre de la asignatura: ED
Id de alumnos matriculados en ED:
1
3
4
Número de estudiantes matriculados en la asignatura ED: 3/3

Pulsa Enter para continuar...

Elija una opción: 4
Ingrese el ID del estudiante: 2
No se ha encontrado al estudiante

Pulsa Enter para continuar...
## 6. Datos fantasma e integridad de ordenación (Obligatorio)
- **Acción:** Consultar expediente del ID `9999`, matricular en `"Inventada"`, y listar los 200 estudiantes y las 10 asignaturas.
- **Resultado esperado:** Mensajes de error controlados sin fallos de memoria (*Segmentation Fault*) y listados mostrados estrictamente ordenados.
- **Salida obtenida:**
Elija una opción: 4
Ingrese el ID del estudiante: 9999
No se ha encontrado al estudiante

Pulsa Enter para continuar...

Elija una opción: 3
Ingrese el nombre de la asignatura: inventada
No se ha encontrado la asignatura

Pulsa Enter para continuar...

Elija una opción: 1
ID: 1, Nombre: Estudiante_1 Apellido_1
ID: 3, Nombre: Estudiante_3 Apellido_3
ID: 4, Nombre: Estudiante_4 Apellido_4
ID: 5, Nombre: Estudiante_5 Apellido_5
ID: 6, Nombre: Estudiante_6 Apellido_6
ID: 7, Nombre: Estudiante_7 Apellido_7
ID: 8, Nombre: Estudiante_8 Apellido_8
ID: 9, Nombre: Estudiante_9 Apellido_9
ID: 10, Nombre: Estudiante_10 Apellido_10
ID: 11, Nombre: Estudiante_11 Apellido_11
ID: 12, Nombre: Estudiante_12 Apellido_12
ID: 13, Nombre: Estudiante_13 Apellido_13
ID: 14, Nombre: Estudiante_14 Apellido_14
ID: 15, Nombre: Estudiante_15 Apellido_15
ID: 16, Nombre: Estudiante_16 Apellido_16
ID: 17, Nombre: Estudiante_17 Apellido_17
ID: 18, Nombre: Estudiante_18 Apellido_18
ID: 19, Nombre: Estudiante_19 Apellido_19
ID: 20, Nombre: Estudiante_20 Apellido_20
ID: 21, Nombre: Estudiante_21 Apellido_21
ID: 22, Nombre: Estudiante_22 Apellido_22
ID: 23, Nombre: Estudiante_23 Apellido_23
ID: 24, Nombre: Estudiante_24 Apellido_24
ID: 25, Nombre: Estudiante_25 Apellido_25
ID: 26, Nombre: Estudiante_26 Apellido_26
ID: 27, Nombre: Estudiante_27 Apellido_27
ID: 28, Nombre: Estudiante_28 Apellido_28
ID: 29, Nombre: Estudiante_29 Apellido_29
ID: 30, Nombre: Estudiante_30 Apellido_30
ID: 31, Nombre: Estudiante_31 Apellido_31
ID: 32, Nombre: Estudiante_32 Apellido_32
ID: 33, Nombre: Estudiante_33 Apellido_33
ID: 34, Nombre: Estudiante_34 Apellido_34
ID: 35, Nombre: Estudiante_35 Apellido_35
ID: 36, Nombre: Estudiante_36 Apellido_36
ID: 37, Nombre: Estudiante_37 Apellido_37
ID: 38, Nombre: Estudiante_38 Apellido_38
ID: 39, Nombre: Estudiante_39 Apellido_39
ID: 40, Nombre: Estudiante_40 Apellido_40
ID: 41, Nombre: Estudiante_41 Apellido_41
ID: 42, Nombre: Estudiante_42 Apellido_42
ID: 43, Nombre: Estudiante_43 Apellido_43
ID: 44, Nombre: Estudiante_44 Apellido_44
ID: 45, Nombre: Estudiante_45 Apellido_45
ID: 46, Nombre: Estudiante_46 Apellido_46
ID: 47, Nombre: Estudiante_47 Apellido_47
ID: 48, Nombre: Estudiante_48 Apellido_48
ID: 49, Nombre: Estudiante_49 Apellido_49
ID: 50, Nombre: Estudiante_50 Apellido_50
ID: 51, Nombre: Estudiante_51 Apellido_51
ID: 52, Nombre: Estudiante_52 Apellido_52
ID: 53, Nombre: Estudiante_53 Apellido_53
ID: 54, Nombre: Estudiante_54 Apellido_54
ID: 55, Nombre: Estudiante_55 Apellido_55
ID: 56, Nombre: Estudiante_56 Apellido_56
ID: 57, Nombre: Estudiante_57 Apellido_57
ID: 58, Nombre: Estudiante_58 Apellido_58
ID: 59, Nombre: Estudiante_59 Apellido_59
ID: 60, Nombre: Estudiante_60 Apellido_60
ID: 61, Nombre: Estudiante_61 Apellido_61
ID: 62, Nombre: Estudiante_62 Apellido_62
ID: 63, Nombre: Estudiante_63 Apellido_63
ID: 64, Nombre: Estudiante_64 Apellido_64
ID: 65, Nombre: Estudiante_65 Apellido_65
ID: 66, Nombre: Estudiante_66 Apellido_66
ID: 67, Nombre: Estudiante_67 Apellido_67
ID: 68, Nombre: Estudiante_68 Apellido_68
ID: 69, Nombre: Estudiante_69 Apellido_69
ID: 70, Nombre: Estudiante_70 Apellido_70
ID: 71, Nombre: Estudiante_71 Apellido_71
ID: 72, Nombre: Estudiante_72 Apellido_72
ID: 73, Nombre: Estudiante_73 Apellido_73
ID: 74, Nombre: Estudiante_74 Apellido_74
ID: 75, Nombre: Estudiante_75 Apellido_75
ID: 76, Nombre: Estudiante_76 Apellido_76
ID: 77, Nombre: Estudiante_77 Apellido_77
ID: 78, Nombre: Estudiante_78 Apellido_78
ID: 79, Nombre: Estudiante_79 Apellido_79
ID: 80, Nombre: Estudiante_80 Apellido_80
ID: 81, Nombre: Estudiante_81 Apellido_81
ID: 82, Nombre: Estudiante_82 Apellido_82
ID: 83, Nombre: Estudiante_83 Apellido_83
ID: 84, Nombre: Estudiante_84 Apellido_84
ID: 85, Nombre: Estudiante_85 Apellido_85
ID: 86, Nombre: Estudiante_86 Apellido_86
ID: 87, Nombre: Estudiante_87 Apellido_87
ID: 88, Nombre: Estudiante_88 Apellido_88
ID: 89, Nombre: Estudiante_89 Apellido_89
ID: 90, Nombre: Estudiante_90 Apellido_90
ID: 91, Nombre: Estudiante_91 Apellido_91
ID: 92, Nombre: Estudiante_92 Apellido_92
ID: 93, Nombre: Estudiante_93 Apellido_93
ID: 94, Nombre: Estudiante_94 Apellido_94
ID: 95, Nombre: Estudiante_95 Apellido_95
ID: 96, Nombre: Estudiante_96 Apellido_96
ID: 97, Nombre: Estudiante_97 Apellido_97
ID: 98, Nombre: Estudiante_98 Apellido_98
ID: 99, Nombre: Estudiante_99 Apellido_99
ID: 100, Nombre: Estudiante_100 Apellido_100
ID: 101, Nombre: Estudiante_101 Apellido_101
ID: 102, Nombre: Estudiante_102 Apellido_102
ID: 103, Nombre: Estudiante_103 Apellido_103
ID: 104, Nombre: Estudiante_104 Apellido_104
ID: 105, Nombre: Estudiante_105 Apellido_105
ID: 106, Nombre: Estudiante_106 Apellido_106
ID: 107, Nombre: Estudiante_107 Apellido_107
ID: 108, Nombre: Estudiante_108 Apellido_108
ID: 109, Nombre: Estudiante_109 Apellido_109
ID: 110, Nombre: Estudiante_110 Apellido_110
ID: 111, Nombre: Estudiante_111 Apellido_111
ID: 112, Nombre: Estudiante_112 Apellido_112
ID: 113, Nombre: Estudiante_113 Apellido_113
ID: 114, Nombre: Estudiante_114 Apellido_114
ID: 115, Nombre: Estudiante_115 Apellido_115
ID: 116, Nombre: Estudiante_116 Apellido_116
ID: 117, Nombre: Estudiante_117 Apellido_117
ID: 118, Nombre: Estudiante_118 Apellido_118
ID: 119, Nombre: Estudiante_119 Apellido_119
ID: 120, Nombre: Estudiante_120 Apellido_120
ID: 121, Nombre: Estudiante_121 Apellido_121
ID: 122, Nombre: Estudiante_122 Apellido_122
ID: 123, Nombre: Estudiante_123 Apellido_123
ID: 124, Nombre: Estudiante_124 Apellido_124
ID: 125, Nombre: Estudiante_125 Apellido_125
ID: 126, Nombre: Estudiante_126 Apellido_126
ID: 127, Nombre: Estudiante_127 Apellido_127
ID: 128, Nombre: Estudiante_128 Apellido_128
ID: 129, Nombre: Estudiante_129 Apellido_129
ID: 130, Nombre: Estudiante_130 Apellido_130
ID: 131, Nombre: Estudiante_131 Apellido_131
ID: 132, Nombre: Estudiante_132 Apellido_132
ID: 133, Nombre: Estudiante_133 Apellido_133
ID: 134, Nombre: Estudiante_134 Apellido_134
ID: 135, Nombre: Estudiante_135 Apellido_135
ID: 136, Nombre: Estudiante_136 Apellido_136
ID: 137, Nombre: Estudiante_137 Apellido_137
ID: 138, Nombre: Estudiante_138 Apellido_138
ID: 139, Nombre: Estudiante_139 Apellido_139
ID: 140, Nombre: Estudiante_140 Apellido_140
ID: 141, Nombre: Estudiante_141 Apellido_141
ID: 142, Nombre: Estudiante_142 Apellido_142
ID: 143, Nombre: Estudiante_143 Apellido_143
ID: 144, Nombre: Estudiante_144 Apellido_144
ID: 145, Nombre: Estudiante_145 Apellido_145
ID: 146, Nombre: Estudiante_146 Apellido_146
ID: 147, Nombre: Estudiante_147 Apellido_147
ID: 148, Nombre: Estudiante_148 Apellido_148
ID: 149, Nombre: Estudiante_149 Apellido_149
ID: 150, Nombre: Estudiante_150 Apellido_150
ID: 151, Nombre: Estudiante_151 Apellido_151
ID: 152, Nombre: Estudiante_152 Apellido_152
ID: 153, Nombre: Estudiante_153 Apellido_153
ID: 154, Nombre: Estudiante_154 Apellido_154
ID: 155, Nombre: Estudiante_155 Apellido_155
ID: 156, Nombre: Estudiante_156 Apellido_156
ID: 157, Nombre: Estudiante_157 Apellido_157
ID: 158, Nombre: Estudiante_158 Apellido_158
ID: 159, Nombre: Estudiante_159 Apellido_159
ID: 160, Nombre: Estudiante_160 Apellido_160
ID: 161, Nombre: Estudiante_161 Apellido_161
ID: 162, Nombre: Estudiante_162 Apellido_162
ID: 163, Nombre: Estudiante_163 Apellido_163
ID: 164, Nombre: Estudiante_164 Apellido_164
ID: 165, Nombre: Estudiante_165 Apellido_165
ID: 166, Nombre: Estudiante_166 Apellido_166
ID: 167, Nombre: Estudiante_167 Apellido_167
ID: 168, Nombre: Estudiante_168 Apellido_168
ID: 169, Nombre: Estudiante_169 Apellido_169
ID: 170, Nombre: Estudiante_170 Apellido_170
ID: 171, Nombre: Estudiante_171 Apellido_171
ID: 172, Nombre: Estudiante_172 Apellido_172
ID: 173, Nombre: Estudiante_173 Apellido_173
ID: 174, Nombre: Estudiante_174 Apellido_174
ID: 175, Nombre: Estudiante_175 Apellido_175
ID: 176, Nombre: Estudiante_176 Apellido_176
ID: 177, Nombre: Estudiante_177 Apellido_177
ID: 178, Nombre: Estudiante_178 Apellido_178
ID: 179, Nombre: Estudiante_179 Apellido_179
ID: 180, Nombre: Estudiante_180 Apellido_180
ID: 181, Nombre: Estudiante_181 Apellido_181
ID: 182, Nombre: Estudiante_182 Apellido_182
ID: 183, Nombre: Estudiante_183 Apellido_183
ID: 184, Nombre: Estudiante_184 Apellido_184
ID: 185, Nombre: Estudiante_185 Apellido_185
ID: 186, Nombre: Estudiante_186 Apellido_186
ID: 187, Nombre: Estudiante_187 Apellido_187
ID: 188, Nombre: Estudiante_188 Apellido_188
ID: 189, Nombre: Estudiante_189 Apellido_189
ID: 190, Nombre: Estudiante_190 Apellido_190
ID: 191, Nombre: Estudiante_191 Apellido_191
ID: 192, Nombre: Estudiante_192 Apellido_192
ID: 193, Nombre: Estudiante_193 Apellido_193
ID: 194, Nombre: Estudiante_194 Apellido_194
ID: 195, Nombre: Estudiante_195 Apellido_195
ID: 196, Nombre: Estudiante_196 Apellido_196
ID: 197, Nombre: Estudiante_197 Apellido_197
ID: 198, Nombre: Estudiante_198 Apellido_198
ID: 199, Nombre: Estudiante_199 Apellido_199
ID: 200, Nombre: Estudiante_200 Apellido_200

Pulsa Enter para continuar...

Elija una opción: 2
Nombre de la asignatura: Algoritmica
Nombre de la asignatura: Bases de Datos
Nombre de la asignatura: ED
Nombre de la asignatura: Estructura de Computadores
Nombre de la asignatura: Estructura de Datos
Nombre de la asignatura: Ingenieria del Software
Nombre de la asignatura: Inteligencia Artificial
Nombre de la asignatura: Programacion
Nombre de la asignatura: Redes de Computadores
Nombre de la asignatura: Seguridad Informatica
Nombre de la asignatura: Sistemas Operativos

Pulsa Enter para continuar...
