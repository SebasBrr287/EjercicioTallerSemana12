#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"
#include <ctype.h>

static void leer_linea(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) { buf[0] = '\0'; return; }
    size_t len = strlen(buf);
    if (len && buf[len-1] == '\n') buf[len-1] = '\0';
}

static int leer_entero(const char *prompt) {
    char buf[64];
    printf("%s", prompt);
    leer_linea(buf, sizeof(buf));
    return atoi(buf);
}

static int is_integer_str(const char *s) {
    if (!s || *s == '\0') return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    int has_digit = 0;
    while (*p) {
        if (!isdigit((unsigned char)*p)) return 0;
        has_digit = 1; p++;
    }
    return has_digit;
}

static int is_float_str(const char *s) {
    if (!s || *s == '\0') return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    int has_digit = 0; int dot_count = 0;
    while (*p) {
        if (*p == '.') { dot_count++; if (dot_count > 1) return 0; }
        else if (!isdigit((unsigned char)*p)) return 0;
        else has_digit = 1;
        p++;
    }
    return has_digit;
}

static int is_alpha_space_str(const char *s) {
    if (!s || *s == '\0') return 0;
    const char *p = s; int has_letter = 0;
    while (*p) {
        if (!(isalpha((unsigned char)*p) || isspace((unsigned char)*p))) return 0;
        if (isalpha((unsigned char)*p)) has_letter = 1;
        p++;
    }
    return has_letter;
}

/* Prototipos para funciones definidas después de `main` */
void opcion_listar_ventas(void);
void opcion_buscar_avanzado(void);

void opcion_agregar(void) {
    Vehiculo v;
    char buf[128];
    /* ID opcional: si el usuario deja vacío o ingresa 0, se autogenera */
    while (1) {
        printf("ID (enter o 0 = autogenerar): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (buf[0] == '\0') { v.id = 0; break; }
        if (!is_integer_str(buf)) { printf("ID inválido: ingrese solo números\n"); continue; }
        long idval = strtol(buf, NULL, 10);
        if (idval == 0) { v.id = 0; break; }
        if (idval < 0) { printf("ID debe ser positivo\n"); continue; }
        if (!validar_id_unico_vehiculo((int)idval)) { printf("ID ya existe, elija otro\n"); continue; }
        v.id = (int)idval; break;
    }

    while (1) {
        printf("Marca: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_alpha_space_str(buf)) { printf("Marca inválida: solo letras y espacios\n"); continue; }
        strncpy(v.marca, buf, sizeof(v.marca)); v.marca[sizeof(v.marca)-1]='\0'; break;
    }

    while (1) {
        printf("Modelo: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_alpha_space_str(buf)) { printf("Modelo inválido: solo letras y espacios\n"); continue; }
        strncpy(v.modelo, buf, sizeof(v.modelo)); v.modelo[sizeof(v.modelo)-1]='\0'; break;
    }

    while (1) {
        printf("Año: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_integer_str(buf)) { printf("Año inválido: ingrese solo números\n"); continue; }
        long an = strtol(buf, NULL, 10);
        if (an < 1900 || an > 2100) { printf("Año fuera de rango (1900-2100)\n"); continue; }
        v.anio = (int)an; break;
    }

    while (1) {
        printf("Precio: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_float_str(buf)) { printf("Precio inválido: ingrese solo números (use . para decimales)\n"); continue; }
        double pr = strtod(buf, NULL);
        if (pr < 0.0) { printf("Precio debe ser >= 0\n"); continue; }
        v.precio = (float)pr; break;
    }

    while (1) {
        printf("Estado (N=Nuevo,U=Usado): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (buf[0] == '\0') { v.estado = 'N'; break; }
        char c = (char)toupper((unsigned char)buf[0]);
        if (c != 'N' && c != 'U') { printf("Estado inválido: solo 'N' o 'U'\n"); continue; }
        v.estado = c; break;
    }
    v.disponible = 1;
    int id = agregar_vehiculo(&v);
    if (id > 0) printf("Vehículo agregado con ID %d\n", id);
    else printf("Error: no se pudo agregar el vehículo\n");
}

static void print_vehiculo_row(const Vehiculo *v) {
    printf("%-4d %-12s %-12s %-6d %10.2f %-7c %-9s\n",
           v->id, v->marca, v->modelo, v->anio, v->precio, v->estado, v->disponible ? "Sí" : "No");
}

void opcion_listar(void) {
    printf("ID   Marca        Modelo       Año    Precio       Estado  Disponible\n");
    printf("---------------------------------------------------------------------\n");
    listar_vehiculos(print_vehiculo_row);
}

void opcion_buscar(void) {
    int id = leer_entero("ID a buscar: ");
    const Vehiculo *v = obtener_vehiculo_por_id(id);
    if (!v) { printf("No encontrado\n"); return; }
    imprimir_vehiculo(v);
}

void opcion_vender(void) {
    int id = leer_entero("ID a vender: ");
    const Vehiculo *veh = obtener_vehiculo_por_id(id);
    if (!veh) { printf("Error: ID no encontrado.\n"); return; }
    if (!veh->disponible) { printf("El vehículo ya está vendido/no disponible.\n"); return; }
    char buf[128];
    printf("¿Registrar venta ahora? (s/n): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
    if (buf[0] == 's' || buf[0] == 'S') {
        Venta v;
        v.id_vehiculo = id;
        /* pedir id venta */
        while (1) {
            printf("ID venta (número >0): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_integer_str(buf)) { printf("ID inválido\n"); continue; }
            long idval = strtol(buf, NULL, 10);
            if (idval <= 0) { printf("ID debe ser >0\n"); continue; }
            if (!validar_id_unico_venta((int)idval)) { printf("ID ya existe\n"); continue; }
            v.id = (int)idval; break;
        }
        while (1) {
            printf("ID cliente: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_integer_str(buf)) { printf("ID cliente inválido\n"); continue; }
            v.id_cliente = (int)strtol(buf, NULL, 10);
            if (buscar_cliente_por_id(v.id_cliente) < 0) { printf("Cliente no existe\n"); continue; }
            break;
        }
        while (1) {
            printf("Precio final: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_float_str(buf)) { printf("Precio inválido\n"); continue; }
            v.precio_final = strtod(buf, NULL);
            if (v.precio_final < 0.0) { printf("Precio debe ser >=0\n"); continue; }
            break;
        }
        printf("Fecha (YYYY-MM-DD): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); strncpy(v.fecha, buf, sizeof(v.fecha)); v.fecha[sizeof(v.fecha)-1] = '\0';
        while (1) {
            printf("Vendedor (nombre): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_alpha_space_str(buf)) { printf("Vendedor inválido: solo letras y espacios\n"); continue; }
            strncpy(v.vendedor, buf, sizeof(v.vendedor)); v.vendedor[sizeof(v.vendedor)-1] = '\0'; break;
        }
        while (1) {
            printf("Comisión del vendedor (por ejemplo 500.50): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_float_str(buf) && !is_integer_str(buf)) { printf("Comisión inválida\n"); continue; }
            double com = strtod(buf, NULL);
            if (com < 0.0) { printf("Comisión debe ser >= 0\n"); continue; }
            v.comision = com; break;
        }
        int res = registrar_venta(&v);
        if (res > 0) {
            printf("Venta registrada con ID %d\n", res);
            if (guardar_ventas(ARCHIVO_VENTAS) == 0) printf("Ventas guardadas en disco.\n");
            opcion_listar_ventas();
        } else printf("Error: no se pudo registrar la venta\n");
    } else {
        if (vender_vehiculo(id) == 0) printf("Vehículo marcado como vendido (sin registro de venta).\n");
        else printf("Error al marcar vehículo como vendido.\n");
    }
}

void cargar_prueba(void) {
    Vehiculo a = {0}; strncpy(a.marca, "Toyota", sizeof(a.marca)); strncpy(a.modelo, "Corolla", sizeof(a.modelo)); a.anio=2019; a.precio=15000; a.estado='U';
    Vehiculo b = {0}; strncpy(b.marca, "Ford", sizeof(b.marca)); strncpy(b.modelo, "Focus", sizeof(b.modelo)); b.anio=2020; b.precio=18000; b.estado='U';
    Vehiculo c = {0}; strncpy(c.marca, "Tesla", sizeof(c.marca)); strncpy(c.modelo, "Model 3", sizeof(c.modelo)); c.anio=2023; c.precio=35000; c.estado='N';
    agregar_vehiculo(&a); agregar_vehiculo(&b); agregar_vehiculo(&c);
    printf("Datos de prueba cargados.\n");
}

void opcion_agregar_cliente(void) {
    Cliente c;
    char buf[128];
    /* ID obligatorio por usuario */
    while (1) {
        printf("ID cliente (número >0): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_integer_str(buf)) { printf("ID inválido: ingrese solo números\n"); continue; }
        long idval = strtol(buf, NULL, 10);
        if (idval <= 0) { printf("ID debe ser mayor que 0\n"); continue; }
        if (!validar_id_unico_cliente((int)idval)) { printf("ID ya existe, elija otro\n"); continue; }
        c.id = (int)idval; break;
    }
    while (1) {
        printf("Nombre: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_alpha_space_str(buf)) { printf("Nombre inválido: solo letras y espacios\n"); continue; }
        strncpy(c.nombre, buf, sizeof(c.nombre)); c.nombre[sizeof(c.nombre)-1] = '\0'; break;
    }
    while (1) {
        printf("Apellido: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_alpha_space_str(buf)) { printf("Apellido inválido: solo letras y espacios\n"); continue; }
        strncpy(c.apellido, buf, sizeof(c.apellido)); c.apellido[sizeof(c.apellido)-1] = '\0'; break;
    }
    printf("DNI: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); strncpy(c.dni, buf, sizeof(c.dni)); c.dni[sizeof(c.dni)-1]='\0';
    printf("Teléfono: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); strncpy(c.telefono, buf, sizeof(c.telefono)); c.telefono[sizeof(c.telefono)-1]='\0';
    while (1) {
        printf("Presupuesto: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (!is_float_str(buf)) { printf("Presupuesto inválido\n"); continue; }
        double pr = strtod(buf, NULL);
        if (pr < 0.0) { printf("Presupuesto debe ser >= 0\n"); continue; }
        c.presupuesto = pr; break;
    }
    int res = agregar_cliente(&c);
    if (res > 0) {
        printf("Cliente agregado con ID %d\n", res);
        if (guardar_clientes(ARCHIVO_CLIENTES) == 0) printf("Clientes guardados en disco.\n");
        else printf("Advertencia: no se pudo guardar clientes en disco.\n");
    } else {
        printf("Error: no se pudo agregar cliente\n");
    }
}

static void print_cliente_row(const Cliente *c) {
    printf("%-4d %-15s %-15s %-12s %-12s %10.2f\n",
           c->id, c->nombre, c->apellido, c->dni, c->telefono, c->presupuesto);
}

void opcion_listar_clientes(void) {
    printf("ID   Nombre          Apellido        DNI          Telefono      Presupuesto\n");
    printf("----------------------------------------------------------------------\n");
    listar_clientes(print_cliente_row);
}

static void print_venta_row(const Venta *v) {
    printf("%-4d %-8d %-8d %10.2f %-12s %-15s %8.2f\n",
           v->id, v->id_vehiculo, v->id_cliente, v->precio_final, v->fecha, v->vendedor, v->comision);
}

    void opcion_listar_ventas(void) {
        printf("ID   VehID   CliID     Precio     Fecha        Vendedor        Comision\n");
        printf("-------------------------------------------------------------------------------\n");
    listar_ventas(print_venta_row);
}

    void opcion_registrar_venta(void) {
        Venta v;
        char buf[128];
        while (1) {
            printf("ID venta (número >0): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_integer_str(buf)) { printf("ID inválido\n"); continue; }
            long idval = strtol(buf, NULL, 10);
            if (idval <= 0) { printf("ID debe ser >0\n"); continue; }
            if (!validar_id_unico_venta((int)idval)) { printf("ID ya existe\n"); continue; }
            v.id = (int)idval; break;
        }
        while (1) {
            printf("ID vehículo: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_integer_str(buf)) { printf("ID vehículo inválido\n"); continue; }
            v.id_vehiculo = (int)strtol(buf, NULL, 10);
            if (buscar_vehiculo_por_id(v.id_vehiculo) < 0) { printf("Vehículo no existe\n"); continue; }
            break;
        }
        while (1) {
            printf("ID cliente: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_integer_str(buf)) { printf("ID cliente inválido\n"); continue; }
            v.id_cliente = (int)strtol(buf, NULL, 10);
            if (buscar_cliente_por_id(v.id_cliente) < 0) { printf("Cliente no existe\n"); continue; }
            break;
        }
        while (1) {
            printf("Precio final: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_float_str(buf)) { printf("Precio inválido\n"); continue; }
            v.precio_final = strtod(buf, NULL);
            if (v.precio_final < 0.0) { printf("Precio debe ser >=0\n"); continue; }
            break;
        }
        printf("Fecha (YYYY-MM-DD): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); strncpy(v.fecha, buf, sizeof(v.fecha)); v.fecha[sizeof(v.fecha)-1] = '\0';
        /* vendedor */
        while (1) {
            printf("Vendedor (nombre): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_alpha_space_str(buf)) { printf("Vendedor inválido: solo letras y espacios\n"); continue; }
            strncpy(v.vendedor, buf, sizeof(v.vendedor)); v.vendedor[sizeof(v.vendedor)-1] = '\0'; break;
        }
        /* comision */
        while (1) {
            printf("Comisión del vendedor (por ejemplo 500.50): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
            if (!is_float_str(buf) && !is_integer_str(buf)) { printf("Comisión inválida\n"); continue; }
            double com = strtod(buf, NULL);
            if (com < 0.0) { printf("Comisión debe ser >= 0\n"); continue; }
            v.comision = com; break;
        }
        int res = registrar_venta(&v);
        if (res > 0) {
            printf("Venta registrada con ID %d\n", res);
            if (guardar_ventas(ARCHIVO_VENTAS) == 0) printf("Ventas guardadas en disco.\n");
            opcion_listar_ventas();
        } else printf("Error: no se pudo registrar venta\n");
    }

int main(void) {
    inicializar_inventario();
    cargar_inventario(ARCHIVO_VEHICULOS);
    cargar_clientes(ARCHIVO_CLIENTES);
    cargar_ventas(ARCHIVO_VENTAS);
    while (1) {
        printf("\n--- SGIC - Menú ---\n");
        printf("1) Agregar vehículo\n");
        printf("2) Listar vehículos\n");
        printf("3) Buscar por ID\n");
        printf("4) Vender vehículo\n");
        printf("5) Cargar datos de prueba\n");
        printf("6) Agregar cliente\n");
        printf("7) Listar clientes\n");
        printf("8) Registrar venta\n");
        printf("9) Listar ventas\n");
        printf("10) Guardar y salir\n");
        printf("11) Buscar vehículos (avanzado)\n");
        printf("Elija opción: ");
        int opc = leer_entero("");
        switch (opc) {
            case 1: opcion_agregar(); break;
            case 2: opcion_listar(); break;
            case 3: opcion_buscar(); break;
            case 4: opcion_vender(); break;
            case 5: cargar_prueba(); break;
            case 6: opcion_agregar_cliente(); break;
            case 7: opcion_listar_clientes(); break;
            case 8: opcion_registrar_venta(); break;
            case 9: opcion_listar_ventas(); break;
            case 10: guardar_inventario(ARCHIVO_VEHICULOS); guardar_clientes(ARCHIVO_CLIENTES); guardar_ventas(ARCHIVO_VENTAS); printf("Guardado. Saliendo.\n"); return 0;
            case 11: opcion_buscar_avanzado(); break;
            default: printf("Opción inválida\n");
        }
    }
    return 0;
}

void opcion_buscar_avanzado(void) {
    char buf[128];
    char marca[64] = "";
    char modelo[64] = "";
    float presupuesto = 0.0f;
    char estado = '\0';

    printf("Búsqueda avanzada: deje vacío para omitir un criterio.\n");
    printf("Marca: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); if (buf[0] != '\0') strncpy(marca, buf, sizeof(marca));
    printf("Modelo: "); leer_linea(buf, sizeof(buf)); trim_inplace(buf); if (buf[0] != '\0') strncpy(modelo, buf, sizeof(modelo));
    while (1) {
        printf("Presupuesto máximo (ej: 20000) (enter = sin límite): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (buf[0] == '\0') { presupuesto = 0.0f; break; }
        if (!is_float_str(buf) && !is_integer_str(buf)) { printf("Presupuesto inválido. Ingrese un número.\n"); continue; }
        presupuesto = (float)strtod(buf, NULL); if (presupuesto < 0.0f) { printf("Presupuesto debe ser >= 0.\n"); continue; } break;
    }
    while (1) {
        printf("Estado (N=Nuevo,U=Usado) (enter = cualquiera): "); leer_linea(buf, sizeof(buf)); trim_inplace(buf);
        if (buf[0] == '\0') { estado = '\0'; break; }
        char c = (char)toupper((unsigned char)buf[0]); if (c != 'N' && c != 'U') { printf("Estado inválido. Use N o U.\n"); continue; }
        estado = c; break;
    }

    printf("Resultados:\n");
    printf("ID   Marca        Modelo       Año    Precio       Estado  Disponible\n");
    printf("---------------------------------------------------------------------\n");
    buscar_vehiculos_avanzada(marca[0] ? marca : NULL, modelo[0] ? modelo : NULL, presupuesto, estado, print_vehiculo_row);
}
