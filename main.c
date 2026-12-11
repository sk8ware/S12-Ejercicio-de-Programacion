#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_VEH 100
#define MAX_CLI 100
#define MAX_VEN 100

#define ARCH_VEH "vehiculos.txt"
#define ARCH_CLI "clientes.txt"
#define ARCH_VEN "ventas.txt"

struct Vehiculo {
    int id;
    char marca[30];
    char modelo[30];
    char tipo[20];        
    char condicion[10];   
    int anio;
    double precio;
    int disponible;       
};

struct Cliente {
    char cedula[11];
    char nombre[50];
    int edad;
};

struct Venta {
    int id;
    char cedula[11];
    int idVehiculo;
    double precio;
    char fecha[11];
};

struct Vehiculo vehiculos[MAX_VEH];
struct Cliente clientes[MAX_CLI];
struct Venta ventas[MAX_VEN];
int totalVeh = 0, totalCli = 0, totalVen = 0;
int opcion;

int leerEntero(const char *mensaje, int minimo, int maximo);
double leerPrecio(const char *mensaje);
void leerTexto(const char *mensaje, char destino[], int largo);
void leerCedula(char cedula[]);
int igualesSinMayusculas(const char a[], const char b[]);
int buscarVehiculoPorId(struct Vehiculo veh[], int total, int id);
int buscarClientePorCedula(struct Cliente cli[], int total, const char cedula[]);

void cargarVehiculos(struct Vehiculo veh[], int *total);
void cargarClientes(struct Cliente cli[], int *total);
void cargarVentas(struct Venta ven[], int *total);
void guardarVehiculos(struct Vehiculo veh[], int total);
void guardarClientes(struct Cliente cli[], int total);
void guardarVentas(struct Venta ven[], int total);
void cargarDatosEjemplo(struct Vehiculo veh[], int *total);

void registrarVehiculo(struct Vehiculo veh[], int *total);
void mostrarVehiculos(struct Vehiculo veh[], int total);
void buscarVehiculos(struct Vehiculo veh[], int total);
void eliminarVehiculo(struct Vehiculo veh[], int *total);
int crearCliente(struct Cliente cli[], int *total, const char cedula[]);
void registrarCliente(struct Cliente cli[], int *total);
void mostrarClientes(struct Cliente cli[], int total);
void registrarVenta(struct Vehiculo veh[], int totalVeh, struct Cliente cli[], int *totalCli,
                    struct Venta ven[], int *totalVen);
void mostrarVentas(struct Venta ven[], int total, struct Vehiculo veh[], int totalVeh,
                   struct Cliente cli[], int totalCli);


int leerEntero(const char *mensaje, int minimo, int maximo) {
    int valor, ok;
    do {
        printf("%s", mensaje);
        ok = scanf("%d", &valor);
        while (getchar() != '\n');
        if (ok != 1 || valor < minimo || valor > maximo) {
            printf("Error: escriba un numero entero entre %d y %d.\n", minimo, maximo);
        }
    } while (ok != 1 || valor < minimo || valor > maximo);
    return valor;
}

double leerPrecio(const char *mensaje) {
    double valor;
    int ok;
    do {
        printf("%s", mensaje);
        ok = scanf("%lf", &valor);
        while (getchar() != '\n');
        if (ok != 1 || valor <= 0) {
            printf("Error: el valor debe ser un numero mayor que cero.\n");
        }
    } while (ok != 1 || valor <= 0);
    return valor;
}

void leerTexto(const char *mensaje, char destino[], int largo) {
    int valido;
    do {
        printf("%s", mensaje);
        fgets(destino, largo, stdin);
        if (strchr(destino, '\n') == NULL) {
            while (getchar() != '\n');
        }
        destino[strcspn(destino, "\n")] = '\0';
        valido = 1;
        if (strlen(destino) == 0) {
            printf("Error: este campo no puede estar vacio.\n");
            valido = 0;
        } else if (strchr(destino, ';') != NULL) {
            printf("Error: no use el signo ';'.\n");
            valido = 0;
        }
    } while (!valido);
}

void leerCedula(char cedula[]) {
    int valida;
    do {
        leerTexto("Cedula (10 digitos): ", cedula, 11);
        valida = (strlen(cedula) == 10);
        for (int i = 0; i < (int)strlen(cedula); i++) {
            if (!isdigit((unsigned char)cedula[i])) {
                valida = 0;
            }
        }
        if (!valida) {
            printf("Error: la cedula debe tener 10 numeros.\n");
        }
    } while (!valida);
}

int igualesSinMayusculas(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

int buscarVehiculoPorId(struct Vehiculo veh[], int total, int id) {
    for (int i = 0; i < total; i++) {
        if (veh[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscarClientePorCedula(struct Cliente cli[], int total, const char cedula[]) {
    for (int i = 0; i < total; i++) {
        if (strcmp(cli[i].cedula, cedula) == 0) {
            return i;
        }
    }
    return -1;
}

void cargarVehiculos(struct Vehiculo veh[], int *total) {
    FILE *f = fopen(ARCH_VEH, "r");
    *total = 0;
    if (f == NULL) {
        return;
    }
    while (*total < MAX_VEH &&
           fscanf(f, "%d;%29[^;];%29[^;];%19[^;];%9[^;];%d;%lf;%d\n",
                  &veh[*total].id, veh[*total].marca, veh[*total].modelo,
                  veh[*total].tipo, veh[*total].condicion, &veh[*total].anio,
                  &veh[*total].precio, &veh[*total].disponible) == 8) {
        (*total)++;
    }
    fclose(f);
}

void cargarClientes(struct Cliente cli[], int *total) {
    FILE *f = fopen(ARCH_CLI, "r");
    *total = 0;
    if (f == NULL) {
        return;
    }
    while (*total < MAX_CLI &&
           fscanf(f, "%10[^;];%49[^;];%d\n",
                  cli[*total].cedula, cli[*total].nombre, &cli[*total].edad) == 3) {
        (*total)++;
    }
    fclose(f);
}

void cargarVentas(struct Venta ven[], int *total) {
    FILE *f = fopen(ARCH_VEN, "r");
    *total = 0;
    if (f == NULL) {
        return;
    }
    while (*total < MAX_VEN &&
           fscanf(f, "%d;%10[^;];%d;%lf;%10[^\n]\n",
                  &ven[*total].id, ven[*total].cedula, &ven[*total].idVehiculo,
                  &ven[*total].precio, ven[*total].fecha) == 5) {
        (*total)++;
    }
    fclose(f);
}

void guardarVehiculos(struct Vehiculo veh[], int total) {
    FILE *f = fopen(ARCH_VEH, "w");
    if (f == NULL) {
        printf("Error: no se pudo guardar en %s\n", ARCH_VEH);
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(f, "%d;%s;%s;%s;%s;%d;%.2f;%d\n", veh[i].id, veh[i].marca, veh[i].modelo,
                veh[i].tipo, veh[i].condicion, veh[i].anio, veh[i].precio, veh[i].disponible);
    }
    fclose(f);
}

void guardarClientes(struct Cliente cli[], int total) {
    FILE *f = fopen(ARCH_CLI, "w");
    if (f == NULL) {
        printf("Error: no se pudo guardar en %s\n", ARCH_CLI);
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(f, "%s;%s;%d\n", cli[i].cedula, cli[i].nombre, cli[i].edad);
    }
    fclose(f);
}

void guardarVentas(struct Venta ven[], int total) {
    FILE *f = fopen(ARCH_VEN, "w");
    if (f == NULL) {
        printf("Error: no se pudo guardar en %s\n", ARCH_VEN);
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(f, "%d;%s;%d;%.2f;%s\n", ven[i].id, ven[i].cedula, ven[i].idVehiculo,
                ven[i].precio, ven[i].fecha);
    }
    fclose(f);
}

void cargarDatosEjemplo(struct Vehiculo veh[], int *total) {
    struct Vehiculo ejemplo[] = {
        {1, "Chevrolet", "D-Max",      "Camioneta", "Usado", 2015, 13500.00, 1},
        {2, "Chevrolet", "Colorado",   "Camioneta", "Usado", 2013, 11800.00, 1},
        {3, "Chevrolet", "Silverado",  "Camioneta", "Usado", 2018, 24500.00, 1},
        {4, "Chevrolet", "Captiva",    "SUV",       "Usado", 2012,  9800.00, 1},
        {5, "Toyota",    "Hilux",      "Camioneta", "Usado", 2016, 21000.00, 1},
        {6, "Chevrolet", "Spark",      "Auto",      "Nuevo", 2025, 15500.00, 1},
        {7, "Kia",       "Sportage",   "SUV",       "Nuevo", 2025, 28900.00, 1},
        {8, "Nissan",    "Frontier",   "Camioneta", "Usado", 2014, 12900.00, 1}
    };
    *total = 8;
    for (int i = 0; i < *total; i++) {
        veh[i] = ejemplo[i];
    }
    guardarVehiculos(veh, *total);
}

void registrarVehiculo(struct Vehiculo veh[], int *total) {
    if (*total >= MAX_VEH) {
        printf("\nError: inventario lleno (maximo %d vehiculos).\n", MAX_VEH);
        return;
    }

    int i = *total;
    int mayorId = 0;
    for (int k = 0; k < *total; k++) {
        if (veh[k].id > mayorId) {
            mayorId = veh[k].id;
        }
    }
    veh[i].id = mayorId + 1;

    printf("\n--- REGISTRAR VEHICULO (ID asignado: %d) ---\n", veh[i].id);
    leerTexto("Marca: ", veh[i].marca, 30);
    leerTexto("Modelo: ", veh[i].modelo, 30);

    int tipo = leerEntero("Tipo (1=Auto, 2=Camioneta, 3=SUV, 4=Furgoneta): ", 1, 4);
    if (tipo == 1) strcpy(veh[i].tipo, "Auto");
    else if (tipo == 2) strcpy(veh[i].tipo, "Camioneta");
    else if (tipo == 3) strcpy(veh[i].tipo, "SUV");
    else strcpy(veh[i].tipo, "Furgoneta");

    int cond = leerEntero("Condicion (1=Nuevo, 2=Usado): ", 1, 2);
    if (cond == 1) strcpy(veh[i].condicion, "Nuevo");
    else strcpy(veh[i].condicion, "Usado");

    veh[i].anio = leerEntero("Anio: ", 1980, 2030);
    veh[i].precio = leerPrecio("Precio en dolares: ");
    veh[i].disponible = 1;

    (*total)++;
    guardarVehiculos(veh, *total);
    printf("\nVehiculo registrado y guardado en el archivo.\n");
}

void mostrarVehiculos(struct Vehiculo veh[], int total) {
    if (total == 0) {
        printf("\n[!] No hay vehiculos registrados.\n");
        return;
    }

    printf("\n%-4s %-12s %-14s %-10s %-7s %-5s %10s  %s\n",
           "ID", "Marca", "Modelo", "Tipo", "Cond.", "Anio", "Precio", "Estado");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-4d %-12.12s %-14.14s %-10s %-7s %-5d %10.2f  %s\n",
               veh[i].id, veh[i].marca, veh[i].modelo, veh[i].tipo, veh[i].condicion,
               veh[i].anio, veh[i].precio, veh[i].disponible ? "Disponible" : "Vendido");
    }
}

void buscarVehiculos(struct Vehiculo veh[], int total) {
    if (total == 0) {
        printf("\n[!] No hay vehiculos registrados.\n");
        return;
    }

    char marca[30];
    printf("\n--- BUSCAR VEHICULOS (preferencias del cliente) ---\n");
    leerTexto("Marca (escriba 'todas' para cualquier marca): ", marca, 30);
    int tipo = leerEntero("Tipo (0=Cualquiera, 1=Auto, 2=Camioneta, 3=SUV, 4=Furgoneta): ", 0, 4);
    int cond = leerEntero("Condicion (0=Cualquiera, 1=Nuevo, 2=Usado): ", 0, 2);
    double maximo = 0;
    int limite = leerEntero("Tiene presupuesto maximo? (1=Si, 0=No): ", 0, 1);
    if (limite == 1) {
        maximo = leerPrecio("Presupuesto maximo en dolares: ");
    }

    char nombreTipo[20] = "", nombreCond[10] = "";
    if (tipo == 1) strcpy(nombreTipo, "Auto");
    else if (tipo == 2) strcpy(nombreTipo, "Camioneta");
    else if (tipo == 3) strcpy(nombreTipo, "SUV");
    else if (tipo == 4) strcpy(nombreTipo, "Furgoneta");
    if (cond == 1) strcpy(nombreCond, "Nuevo");
    else if (cond == 2) strcpy(nombreCond, "Usado");

    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        int cumple = veh[i].disponible;
        if (!igualesSinMayusculas(marca, "todas") && !igualesSinMayusculas(marca, veh[i].marca)) cumple = 0;
        if (tipo != 0 && strcmp(nombreTipo, veh[i].tipo) != 0) cumple = 0;
        if (cond != 0 && strcmp(nombreCond, veh[i].condicion) != 0) cumple = 0;
        if (limite == 1 && veh[i].precio > maximo) cumple = 0;

        if (cumple) {
            if (encontrados == 0) {
                printf("\n%-4s %-12s %-14s %-10s %-7s %-5s %10s\n",
                       "ID", "Marca", "Modelo", "Tipo", "Cond.", "Anio", "Precio");
                printf("-----------------------------------------------------------------------\n");
            }
            printf("%-4d %-12.12s %-14.14s %-10s %-7s %-5d %10.2f\n",
                   veh[i].id, veh[i].marca, veh[i].modelo, veh[i].tipo, veh[i].condicion,
                   veh[i].anio, veh[i].precio);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("\nNo hay vehiculos disponibles con esas caracteristicas.\n");
    } else {
        printf("\nSe encontraron %d vehiculo(s).\n", encontrados);
    }
}

void eliminarVehiculo(struct Vehiculo veh[], int *total) {
    if (*total == 0) {
        printf("\n[!] No hay vehiculos registrados para eliminar.\n");
        return;
    }

    mostrarVehiculos(veh, *total);

    int id = leerEntero("\nID del vehiculo a eliminar: ", 1, 999999);
    int pos = buscarVehiculoPorId(veh, *total, id);

    if (pos == -1) {
        printf("\nVehiculo no encontrado.\n");
        return;
    }
    if (!veh[pos].disponible) {
        printf("\nNo se puede eliminar: ese vehiculo ya fue vendido y esta en el historial de ventas.\n");
        return;
    }

    for (int i = pos; i < *total - 1; i++) {
        veh[i] = veh[i + 1];
    }
    (*total)--;
    guardarVehiculos(veh, *total);
    printf("\nVehiculo eliminado correctamente.\n");
}

int crearCliente(struct Cliente cli[], int *total, const char cedula[]) {
    if (*total >= MAX_CLI) {
        printf("\nError: no hay espacio para mas clientes.\n");
        return -1;
    }
    int i = *total;
    strcpy(cli[i].cedula, cedula);
    leerTexto("Nombre completo: ", cli[i].nombre, 50);
    cli[i].edad = leerEntero("Edad: ", 18, 110);
    (*total)++;
    guardarClientes(cli, *total);
    printf("\nCliente registrado correctamente.\n");
    return i;
}

void registrarCliente(struct Cliente cli[], int *total) {
    char cedula[11];
    printf("\n--- REGISTRAR CLIENTE ---\n");
    leerCedula(cedula);
    if (buscarClientePorCedula(cli, *total, cedula) != -1) {
        printf("\nEse cliente ya esta registrado.\n");
        return;
    }
    crearCliente(cli, total, cedula);
}

void mostrarClientes(struct Cliente cli[], int total) {
    if (total == 0) {
        printf("\n[!] No hay clientes registrados.\n");
        return;
    }
    printf("\n%-12s %-30s %s\n", "Cedula", "Nombre", "Edad");
    printf("------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-12s %-30.30s %d\n", cli[i].cedula, cli[i].nombre, cli[i].edad);
    }
}

void registrarVenta(struct Vehiculo veh[], int totalVeh, struct Cliente cli[], int *totalCli,
                    struct Venta ven[], int *totalVen) {
    if (*totalVen >= MAX_VEN) {
        printf("\nError: historial de ventas lleno.\n");
        return;
    }

    char cedula[11];
    printf("\n--- REGISTRAR VENTA ---\n");
    leerCedula(cedula);

    int posCli = buscarClientePorCedula(cli, *totalCli, cedula);
    if (posCli == -1) {
        printf("Cliente nuevo: registre sus datos.\n");
        posCli = crearCliente(cli, totalCli, cedula);
        if (posCli == -1) {
            return;
        }
    } else {
        printf("Cliente: %s\n", cli[posCli].nombre);
    }

    mostrarVehiculos(veh, totalVeh);
    int id = leerEntero("\nID del vehiculo a vender: ", 1, 999999);
    int posVeh = buscarVehiculoPorId(veh, totalVeh, id);

    if (posVeh == -1) {
        printf("\nVehiculo no encontrado. No se hizo la venta.\n");
        return;
    }
    if (!veh[posVeh].disponible) {
        printf("\nEse vehiculo ya fue vendido. No se hizo la venta.\n");
        return;
    }

    printf("\nVehiculo: %s %s (%s, %d) - Precio: $%.2f\n", veh[posVeh].marca, veh[posVeh].modelo,
           veh[posVeh].condicion, veh[posVeh].anio, veh[posVeh].precio);
    int confirmar = leerEntero("Confirmar venta? (1=Si, 0=No): ", 0, 1);
    if (confirmar == 0) {
        printf("\nVenta cancelada.\n");
        return;
    }

    int i = *totalVen;
    ven[i].id = (i == 0) ? 1 : ven[i - 1].id + 1;
    strcpy(ven[i].cedula, cedula);
    ven[i].idVehiculo = veh[posVeh].id;
    ven[i].precio = veh[posVeh].precio;

    time_t ahora = time(NULL);
    strftime(ven[i].fecha, 11, "%d/%m/%Y", localtime(&ahora));

    veh[posVeh].disponible = 0;
    (*totalVen)++;

    guardarVehiculos(veh, totalVeh);
    guardarVentas(ven, *totalVen);
    printf("\nVenta registrada y guardada en el archivo.\n");
}

void mostrarVentas(struct Venta ven[], int total, struct Vehiculo veh[], int totalVeh,
                   struct Cliente cli[], int totalCli) {
    if (total == 0) {
        printf("\n[!] No hay ventas registradas.\n");
        return;
    }

    double suma = 0;
    printf("\n%-4s %-11s %-24s %-24s %10s\n", "N", "Fecha", "Cliente", "Vehiculo", "Precio");
    printf("-----------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        int pc = buscarClientePorCedula(cli, totalCli, ven[i].cedula);
        int pv = buscarVehiculoPorId(veh, totalVeh, ven[i].idVehiculo);
        char vehiculo[60] = "(eliminado)";
        if (pv != -1) {
            sprintf(vehiculo, "%s %s", veh[pv].marca, veh[pv].modelo);
        }
        printf("%-4d %-11s %-24.24s %-24.24s %10.2f\n", ven[i].id, ven[i].fecha,
               pc != -1 ? cli[pc].nombre : ven[i].cedula, vehiculo, ven[i].precio);
        suma += ven[i].precio;
    }
    printf("\nTotal vendido: $%.2f en %d venta(s).\n", suma, total);
}

int main() {
    FILE *prueba = fopen(ARCH_VEH, "r");
    if (prueba == NULL) {
        cargarDatosEjemplo(vehiculos, &totalVeh);   /* primera vez: crea el archivo con datos de ejemplo */
    } else {
        fclose(prueba);
        cargarVehiculos(vehiculos, &totalVeh);
    }
    cargarClientes(clientes, &totalCli);
    cargarVentas(ventas, &totalVen);

    do {
        printf("\n========================================\n");
        printf("      CONCESIONARIA RUEDAS DE ORO       \n");
        printf("========================================\n");
        printf("1. Registrar vehiculo\n");
        printf("2. Ver inventario de vehiculos\n");
        printf("3. Buscar vehiculos (preferencias del cliente)\n");
        printf("4. Eliminar vehiculo\n");
        printf("5. Registrar cliente\n");
        printf("6. Ver clientes\n");
        printf("7. Registrar venta\n");
        printf("8. Ver ventas realizadas\n");
        printf("9. Salir\n");
        printf("----------------------------------------\n");
        printf("Escoja una opcion (1-9): ");

        if (scanf("%d", &opcion) != 1) {
            opcion = 0;
        }
        while (getchar() != '\n');

        switch (opcion) {
            case 1:
                registrarVehiculo(vehiculos, &totalVeh);
                break;
            case 2:
                mostrarVehiculos(vehiculos, totalVeh);
                break;
            case 3:
                buscarVehiculos(vehiculos, totalVeh);
                break;
            case 4:
                eliminarVehiculo(vehiculos, &totalVeh);
                break;
            case 5:
                registrarCliente(clientes, &totalCli);
                break;
            case 6:
                mostrarClientes(clientes, totalCli);
                break;
            case 7:
                registrarVenta(vehiculos, totalVeh, clientes, &totalCli, ventas, &totalVen);
                break;
            case 8:
                mostrarVentas(ventas, totalVen, vehiculos, totalVeh, clientes, totalCli);
                break;
            case 9:
                printf("\nSaliendo del sistema. Hasta luego!\n");
                break;
            default:
                printf("\n[X] Opcion invalida, intente otra vez.\n");
                break;
        }
    } while (opcion != 9);

    return 0;
}
