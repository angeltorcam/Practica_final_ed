#!/bin/bash

# Ejecutable del proyecto (cámbialo si tu binario se llama distinto)
EJECUTABLE="./build/matriculas"
SALIDA="resultado_pruebas.txt"

if [ ! -f "$EJECUTABLE" ]; then
    echo "No se encuentra $EJECUTABLE. Compilando con make..."
    make
fi

echo "Ejecutando batería de pruebas..."

# Se envían las entradas exactamente en el orden que pide el menú y las pausas cin.get()
$EJECUTABLE << 'EOF' | tee "$SALIDA"
9
1
ED

9
1
ED

9
2
ED

9
3
ED

9
4
ED

3
ed

4
4

10
1
ED

4
4

19

15

4
4

19

6
2

3
ED

4
2

19

4
9999

9
1
Inventada

3
inventada

1

2

0
EOF

echo ""
echo "Pruebas finalizadas. Salida completa guardada en $SALIDA"