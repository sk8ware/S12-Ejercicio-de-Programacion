#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TEXTO 60
#define VEHICULOS "vehiculos.dat"
#define CLIENTES "clientes.dat"
#define VENTAS "ventas.dat"

typedef struct {
    int id;
    char marca[TEXTO], modelo[TEXTO];
    int tipo, condicion, anio;
    double precio;
} Vehiculo;

typedef struct {
    int id;
    char nombre[TEXTO];
    int edad;
    char marca[TEXTO];
    int tipo, condicion;
    double presupuesto;
} Cliente;

typedef struct {
    int id, idVehiculo, idCliente;
    char vendedor[TEXTO];
    double precio;
} Venta;

char tipos[5][12] = {"Cualquiera", "Automovil", "Camioneta", "SUV", "Otro"};
char condiciones[3][12] = {"Cualquiera", "Nuevo", "Usado"};

int leerLinea(char mensaje[], char texto[], int capacidad) {
    int letra, n;
    printf("%s", mensaje);
    if (fgets(texto, capacidad, stdin) == NULL) exit(0);
    n = strlen(texto);
    if (n > 0 && texto[n - 1] == '\n') {
        texto[n - 1] = '\0';
        return 1;
    }
    letra = getchar();
    if (letra == '\n' || letra == EOF) return 1;
    while (letra != '\n' && letra != EOF) letra = getchar();
    printf("Entrada demasiado larga.\n");
    return 0;
}

void leerTexto(char mensaje[], char texto[], int opcional) {
    int i;
    while (1) {
        if (leerLinea(mensaje, texto, TEXTO)) {
            if (opcional && texto[0] == '\0') return;
            for (i = 0; texto[i] != '\0'; i++) {
                if (texto[i] != ' ' && texto[i] != '\t') return;
            }
            printf("El campo no puede estar vacio.\n");
        }
    }
}

int leerEntero(char mensaje[], int min, int max) {
    char linea[100], extra;
    int n;
    while (1) {
        if (leerLinea(mensaje, linea, 100)) {
            if (sscanf(linea, "%9d %c", &n, &extra) == 1 && n >= min && n <= max) return n;
            printf("Ingrese un entero entre %d y %d.\n", min, max);
        }
    }
}

double leerMonto(char mensaje[]) {
    char linea[100], extra;
    double n;
    while (1) {
        if (leerLinea(mensaje, linea, 100)) {
            if (sscanf(linea, "%lf %c", &n, &extra) == 1 && n >= 0.01 && n <= 100000000) return n;
            printf("Ingrese un monto positivo valido.\n");
        }
    }
}

int mismaMarca(char a[], char b[]) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}

int buscarVehiculo(int id, Vehiculo *v) {
    FILE *f = fopen(VEHICULOS, "rb");
    if (f == NULL) return 0;
    while (fread(v, sizeof(Vehiculo), 1, f) == 1) {
        if (v->id == id) { fclose(f); return 1; }
    }
    fclose(f);
    return 0;
}

int buscarCliente(int id, Cliente *c) {
    FILE *f = fopen(CLIENTES, "rb");
    if (f == NULL) return 0;
    while (fread(c, sizeof(Cliente), 1, f) == 1) {
        if (c->id == id) { fclose(f); return 1; }
    }
    fclose(f);
    return 0;
}

int vendido(int id) {
    Venta v;
    FILE *f = fopen(VENTAS, "rb");
    if (f == NULL) return 0;
    while (fread(&v, sizeof(Venta), 1, f) == 1) {
        if (v.idVehiculo == id) { fclose(f); return 1; }
    }
    fclose(f);
    return 0;
}

int cumple(Vehiculo v, Cliente c) {
    return (c.marca[0] == '\0' || mismaMarca(v.marca, c.marca)) &&
           (c.tipo == 0 || c.tipo == v.tipo) &&
           (c.condicion == 0 || c.condicion == v.condicion) && v.precio <= c.presupuesto;
}

void registrarVehiculo(void) {
    Vehiculo v = {0};
    FILE *f;
    leerTexto("Marca: ", v.marca, 0);
    leerTexto("Modelo: ", v.modelo, 0);
    puts("1. Automovil | 2. Camioneta | 3. SUV | 4. Otro");
    v.tipo = leerEntero("Tipo: ", 1, 4);
    v.condicion = leerEntero("Condicion (1. Nuevo / 2. Usado): ", 1, 2);
    v.anio = leerEntero("Anio: ", 1886, 2027);
    v.precio = leerMonto("Precio: $");
    Vehiculo anterior;
    v.id = 1;
    f = fopen(VEHICULOS, "rb");
    if (f != NULL) {
        while (fread(&anterior, sizeof(Vehiculo), 1, f) == 1)
            if (anterior.id >= v.id) v.id = anterior.id + 1;
        fclose(f);
    }
    f = fopen(VEHICULOS, "ab");
    if (f == NULL) { puts("Error al abrir archivo."); return; }
    int guardado = fwrite(&v, sizeof(Vehiculo), 1, f);
    if (fclose(f) == 0 && guardado == 1) printf("Vehiculo registrado. ID: %d\n", v.id);
    else puts("Error al guardar.");
}

int mostrarVehiculos(Cliente *c) {
    Vehiculo v;
    int total = 0, estado;
    FILE *f = fopen(VEHICULOS, "rb");
    if (f != NULL) {
        while (fread(&v, sizeof(Vehiculo), 1, f) == 1) {
            estado = vendido(v.id);
            if (c == NULL || (!estado && cumple(v, *c))) {
                printf("%d | %s %s | %s | %s | %d | $%.2f | %s\n", v.id, v.marca, v.modelo,
                       tipos[v.tipo], condiciones[v.condicion], v.anio, v.precio, estado ? "Vendido" : "Disponible");
                total++;
            }
        }
        fclose(f);
    }
    printf("Vehiculos encontrados: %d\n", total);
    return total;
}

void registrarCliente(void) {
    Cliente c = {0};
    FILE *f;
    leerTexto("Nombre: ", c.nombre, 0);
    c.edad = leerEntero("Edad: ", 18, 120);
    leerTexto("Marca preferida (Enter para cualquiera): ", c.marca, 1);
    puts("0. Cualquiera | 1. Automovil | 2. Camioneta | 3. SUV | 4. Otro");
    c.tipo = leerEntero("Tipo: ", 0, 4);
    c.condicion = leerEntero("Condicion (0. Cualquiera / 1. Nuevo / 2. Usado): ", 0, 2);
    c.presupuesto = leerMonto("Presupuesto: $");
    Cliente anterior;
    c.id = 1;
    f = fopen(CLIENTES, "rb");
    if (f != NULL) {
        while (fread(&anterior, sizeof(Cliente), 1, f) == 1)
            if (anterior.id >= c.id) c.id = anterior.id + 1;
        fclose(f);
    }
    f = fopen(CLIENTES, "ab");
    if (f == NULL) { puts("Error al abrir archivo."); return; }
    int guardado = fwrite(&c, sizeof(Cliente), 1, f);
    if (fclose(f) == 0 && guardado == 1) printf("Cliente registrado. ID: %d\n", c.id);
    else puts("Error al guardar.");
}

int mostrarClientes(void) {
    Cliente c;
    int total = 0;
    FILE *f = fopen(CLIENTES, "rb");
    if (f != NULL) {
        while (fread(&c, sizeof(Cliente), 1, f) == 1) {
            printf("%d | %s | %d anios | %s | %s | %s | $%.2f\n", c.id, c.nombre, c.edad,
                   c.marca[0] ? c.marca : "Cualquiera", tipos[c.tipo], condiciones[c.condicion], c.presupuesto);
            total++;
        }
        fclose(f);
    }
    if (total == 0) puts("No hay clientes registrados.");
    return total;
}

int seleccionarCliente(Cliente *c) {
    int id;
    if (mostrarClientes() == 0) return 0;
    do {
        id = leerEntero("ID cliente (0 para cancelar): ", 0, 999999999);
        if (id == 0) return 0;
        if (buscarCliente(id, c)) return 1;
        puts("Cliente no encontrado.");
    } while (1);
}

void consultar(int realizarVenta) {
    Cliente c;
    Vehiculo v;
    Venta venta = {0};
    FILE *f;
    int id;
    if (!seleccionarCliente(&c) || mostrarVehiculos(&c) == 0 || !realizarVenta) return;
    do {
        id = leerEntero("ID vehiculo (0 para cancelar): ", 0, 999999999);
        if (id == 0) return;
        if (!buscarVehiculo(id, &v)) puts("Vehiculo no encontrado.");
        else if (vendido(id)) puts("Vehiculo ya vendido.");
        else if (!cumple(v, c)) puts("No cumple las preferencias o presupuesto.");
        else break;
    } while (1);
    leerTexto("Vendedor: ", venta.vendedor, 0);
    printf("%s compra %s %s por $%.2f\n", c.nombre, v.marca, v.modelo, v.precio);
    if (leerEntero("Confirmar venta (1. Si / 0. No): ", 0, 1) == 0) return;
    venta.idCliente = c.id;
    venta.idVehiculo = v.id;
    venta.precio = v.precio;
    Venta anterior;
    venta.id = 1;
    f = fopen(VENTAS, "rb");
    if (f != NULL) {
        while (fread(&anterior, sizeof(Venta), 1, f) == 1)
            if (anterior.id >= venta.id) venta.id = anterior.id + 1;
        fclose(f);
    }
    f = fopen(VENTAS, "ab");
    if (f == NULL) { puts("Error al abrir archivo."); return; }
    int guardado = fwrite(&venta, sizeof(Venta), 1, f);
    if (fclose(f) == 0 && guardado == 1) printf("Venta registrada. ID: %d\n", venta.id);
    else puts("Error al guardar.");
}

void mostrarVentas(void) {
    Venta venta;
    Cliente c;
    Vehiculo v;
    FILE *f = fopen(VENTAS, "rb");
    if (f == NULL) { puts("No hay ventas registradas."); return; }
    while (fread(&venta, sizeof(Venta), 1, f) == 1) {
        if (buscarCliente(venta.idCliente, &c) && buscarVehiculo(venta.idVehiculo, &v))
            printf("%d | %s | %s %s | Vendedor: %s | $%.2f\n", venta.id, c.nombre, v.marca, v.modelo, venta.vendedor, venta.precio);
        else printf("Venta %d | Cliente ID %d | Vehiculo ID %d | %s | $%.2f\n",
                    venta.id, venta.idCliente, venta.idVehiculo, venta.vendedor, venta.precio);
    }
    fclose(f);
}

int main(void) {
    int opcion;
    do {
        puts("\n=== CONCESIONARIA RUEDAS DE ORO ===\n1. Registrar vehiculo\n2. Mostrar inventario\n"
             "3. Registrar cliente\n4. Mostrar clientes\n5. Buscar vehiculos para cliente\n"
             "6. Registrar venta\n7. Historial de ventas\n0. Salir");
        opcion = leerEntero("Opcion: ", 0, 7);
        switch (opcion) {
            case 1: registrarVehiculo(); break;
            case 2: mostrarVehiculos(NULL); break;
            case 3: registrarCliente(); break;
            case 4: mostrarClientes(); break;
            case 5: consultar(0); break;
            case 6: consultar(1); break;
            case 7: mostrarVentas(); break;
        }
    } while (opcion != 0);
    return 0;
}
