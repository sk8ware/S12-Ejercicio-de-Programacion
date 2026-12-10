# Concesionaria Ruedas de Oro – SGIC

Sistema de Gestión de Inventario y Clientes desarrollado en C
para registrar vehículos, gestionar clientes, buscar vehículos
según sus preferencias y registrar ventas.

Los datos se almacenan mediante archivos binarios, permitiendo
conservar la información después de cerrar el programa.

## Información del proyecto

- Universidad: Universidad de Las Américas (UDLA)
- Carrera: Ingeniería de Software
- Asignatura: ISWZ1102 – Programación I

## Integrantes

- Anthony López
- Leandro Macías

## Requisitos

- Visual Studio Code.
- Git.
- Compilador GCC (MinGW-w64 para Windows).

## 1. Clonar el repositorio

1. Abrir Visual Studio Code.
2. Presionar `Ctrl + Shift + P`.
3. Seleccionar la opción `Git: Clone`.
4. Pegar la URL del repositorio de GitHub.
5. Seleccionar la carpeta donde se guardará el proyecto.
6. Abrir la carpeta del proyecto en Visual Studio Code.

## 2. Compilar el programa

Abrir la terminal integrada de Visual Studio Code y verificar
que se encuentre en la carpeta donde está el archivo `main.c`.

Comprobar que GCC esté instalado:

```powershell
gcc --version
```

Compilar el código fuente para generar el ejecutable:

```powershell
gcc main.c -o sgic.exe
```

## 3. Ejecutar el programa

Ejecutar el siguiente comando en la terminal:

```powershell
.\sgic.exe
```

## 4. Funcionalidades

| Opción | Funcionalidad |
|--------|---------------|
| 1 | Registrar vehículos. |
| 2 | Mostrar el inventario de vehículos. |
| 3 | Registrar clientes y sus preferencias. |
| 4 | Mostrar los clientes registrados. |
| 5 | Buscar vehículos según preferencias y presupuesto. |
| 6 | Registrar una venta. |
| 7 | Consultar el historial de ventas. |
| 0 | Salir del programa. |

## 5. Modo de uso

1. Registrar los vehículos disponibles mediante la opción 1.
2. Registrar al cliente y sus preferencias mediante la opción 3.
3. Buscar vehículos que cumplan con los requisitos y presupuesto
   del cliente mediante la opción 5.
4. Seleccionar la opción 6 e ingresar el ID del cliente,
   el ID del vehículo y el nombre del vendedor.
5. Confirmar la venta.
6. Consultar el inventario actualizado o el historial de ventas.

El sistema valida cada dato al momento de ingresarlo y evita
que un vehículo vendido pueda ser comercializado nuevamente.

## 6. Almacenamiento de datos

El programa genera automáticamente los siguientes archivos:

- `vehiculos.dat`: información de los vehículos.
- `clientes.dat`: información de los clientes.
- `ventas.dat`: historial de ventas realizadas.

Estos archivos permiten conservar la información después de
cerrar y volver a ejecutar el programa.
