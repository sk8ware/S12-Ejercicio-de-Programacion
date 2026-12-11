# Concesionaria Ruedas de Oro – SGIC

Sistema de Gestión de Inventario y Clientes desarrollado en C. Permite administrar vehículos, registrar clientes, buscar vehículos según sus preferencias y registrar ventas. Los datos se conservan mediante archivos de texto.

## Integrantes

- Anthony López
- Leandro Macías

**Universidad:** Universidad de Las Américas (UDLA)  
**Carrera:** Ingeniería de Software  
**Asignatura:** ISWZ1102 – Programación I

## Requisitos

- Windows 10 u 11.
- Visual Studio Code.
- Git.
- Compilador GCC (MinGW-w64), disponible en el PATH de Windows.

## 1. Clonar el repositorio

1. Abrir Visual Studio Code.
2. Presionar `Ctrl + Shift + P`.
3. Seleccionar `Git: Clone`.
4. Pegar la URL del repositorio de GitHub.
5. Seleccionar una carpeta y abrir el proyecto.

## 2. Compilar el programa

Abrir la terminal PowerShell de Visual Studio Code en la carpeta donde se encuentra `concesionaria.c`.

Verificar que GCC esté instalado:

```powershell
gcc --version
```

Generar el ejecutable:

```powershell
gcc concesionaria.c -o concesionaria.exe
```

## 3. Ejecutar el programa

```powershell
.\concesionaria.exe
```

En la primera ejecución, si no existe `vehiculos.txt`, el sistema carga ocho vehículos de ejemplo.

## 4. Funcionalidades

| Opción | Funcionalidad |
| --- | --- |
| 1 | Registrar un vehículo. |
| 2 | Ver el inventario y el estado de los vehículos. |
| 3 | Buscar vehículos disponibles por marca, tipo, condición y presupuesto. |
| 4 | Eliminar un vehículo que no haya sido vendido. |
| 5 | Registrar un cliente mediante su cédula, nombre y edad. |
| 6 | Ver los clientes registrados. |
| 7 | Registrar una venta y actualizar la disponibilidad del vehículo. |
| 8 | Consultar el historial de ventas y el total vendido. |
| 9 | Salir del sistema. |

## 5. Modo de uso

1. Consultar el inventario con la opción 2 o agregar vehículos con la opción 1.
2. Buscar vehículos con la opción 3 e ingresar las preferencias y el presupuesto del cliente, si corresponde.
3. Registrar al cliente con la opción 5, si todavía no está registrado.
4. Seleccionar la opción 7, ingresar la cédula del cliente y el ID del vehículo seleccionado. Si el cliente es nuevo, el sistema permite registrarlo durante la venta.
5. Confirmar la venta ingresando `1` o cancelarla ingresando `0`.
6. Consultar el historial de ventas con la opción 8.

El sistema valida los campos de entrada, evita registrar clientes con cédulas duplicadas y no permite vender nuevamente un vehículo vendido. Cada venta confirmada registra la fecha automáticamente.

## 6. Almacenamiento de datos

El programa genera los siguientes archivos de texto conforme se guardan los registros:

| Archivo | Contenido |
| --- | --- |
| `vehiculos.txt` | Inventario, precios y disponibilidad. |
| `clientes.txt` | Cédula, nombre y edad de los clientes. |
| `ventas.txt` | Identificador de venta, cédula del cliente, ID del vehículo, precio y fecha. |

Los registros se separan mediante punto y coma (`;`) y se recuperan al iniciar el programa. El sistema admite hasta 100 vehículos, 100 clientes y 100 ventas.
