# SGIC — Concesionaria Ruedas de Oro

Taller colaborativo S12 | ISWZ1102 — Programación I | UDLA

## Compilación y ejecución

En Windows con GCC (MinGW), desde la carpeta del proyecto en PowerShell:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o sgic.exe -lm
.\sgic.exe
```

En Linux:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o sgic -lm
./sgic
```

En Visual Studio (no Visual Studio Code), también se puede crear un proyecto de consola vacío, agregar `main.c` como archivo de origen C y ejecutar con Ctrl+F5.

## Funciones

1. Registrar vehículos.
2. Consultar inventario con estado disponible/vendido.
3. Registrar clientes y preferencias.
4. Consultar clientes.
5. Filtrar vehículos disponibles por marca, tipo, condición y presupuesto del cliente.
6. Registrar ventas con confirmación y validación de disponibilidad, preferencias y presupuesto.
7. Consultar historial de ventas.
8. Salir.

## Persistencia

Se utilizan estructuras y archivos binarios (`fopen`, `fread`, `fwrite`, `fclose`). Los archivos se crean al registrar el primer dato de cada tipo, en el directorio de trabajo del programa. Los identificadores se calculan a partir de los registros almacenados. El estado vendido se obtiene consultando `ventas.dat`, por lo que una venta no requiere modificar dos archivos. No existe un límite fijo de registros en memoria. El programa está diseñado para un único operador a la vez; los archivos binarios deben reutilizarse con una compilación compatible.

## Caso de prueba

Registrar los siguientes vehículos de ejemplo (datos ficticios):

| Marca | Modelo | Tipo | Condición | Año | Precio |
| --- | --- | --- | --- | --- | --- |
| Chevrolet | D-Max | Camioneta | Usado | 2017 | 13500 |
| Chevrolet | Colorado | Camioneta | Usado | 2020 | 18000 |
| Toyota | Hilux | Camioneta | Usado | 2016 | 13900 |
| Chevrolet | Silverado | Camioneta | Nuevo | 2025 | 45000 |
| Chevrolet | LUV | Camioneta | Usado | 2005 | 10000 |

Registrar a Ruben, 56 años, marca preferida Chevrolet, tipo camioneta, condición usado, presupuesto 14000. La búsqueda debe mostrar D-Max y LUV. Registrar la venta de D-Max a Ruben con Jose como vendedor. Comprobar que D-Max aparece vendido y la búsqueda solo devuelve LUV.

`caso_prueba.txt` contiene las entradas de una prueba automatizada que también comprueba entradas inválidas, vehículo fuera de presupuesto, doble venta y cancelación. Para reproducirla, ejecutar en una carpeta de pruebas **sin archivos .dat previos**. En PowerShell:

```powershell
Get-Content caso_prueba.txt | .\sgic.exe
```

En Linux:

```bash
./sgic < caso_prueba.txt
```

`evidencia_prueba.txt` y `evidencia_persistencia.txt` contienen las salidas reales obtenidas en GCC. No se incluyen archivos .dat iniciales: el sistema comienza vacío.

## Archivos del proyecto

- `main.c`: código fuente completo.
- `README.md`: instrucciones de ejecución y caso de prueba.
- `caso_prueba.txt`: entradas para reproducir el caso.
- `evidencia_prueba.txt`: salida de ejecución inicial.
- `evidencia_persistencia.txt`: salida real después de reiniciar.
- `informe_base.md`: texto base del informe y espacios para capturas propias.
