#include "funciones.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

static Vehiculo inventario[MAX_VEHICULOS];
static int numVehiculos = 0;
static int siguienteId = 1;
static Cliente clientes[MAX_CLIENTES];
static int numClientes = 0;
static Venta ventas[MAX_VENTAS];
static int numVentas = 0;

void inicializar_inventario(void) {
    numVehiculos = 0;
    siguienteId = 1;
}

int cargar_inventario(const char *ruta) {
    FILE *f = fopen(ruta, "rb");
    if (!f) {
        inicializar_inventario();
        return -1;
    }
    if (fread(&siguienteId, sizeof(siguienteId), 1, f) != 1) {
        fclose(f);
        inicializar_inventario();
        return -1;
    }
    if (fread(&numVehiculos, sizeof(numVehiculos), 1, f) != 1) {
        fclose(f);
        inicializar_inventario();
        return -1;
    }
    if (numVehiculos < 0 || numVehiculos > MAX_VEHICULOS) {
        fclose(f);
        inicializar_inventario();
        return -1;
    }
    if (fread(inventario, sizeof(Vehiculo), numVehiculos, f) != (size_t)numVehiculos) {
        fclose(f);
        inicializar_inventario();
        return -1;
    }
    fclose(f);
    return 0;
}

int guardar_inventario(const char *ruta) {
    FILE *f = fopen(ruta, "wb");
    if (!f) return -1;
    if (fwrite(&siguienteId, sizeof(siguienteId), 1, f) != 1) { fclose(f); return -1; }
    if (fwrite(&numVehiculos, sizeof(numVehiculos), 1, f) != 1) { fclose(f); return -1; }
    if (numVehiculos > 0) {
        if (fwrite(inventario, sizeof(Vehiculo), numVehiculos, f) != (size_t)numVehiculos) { fclose(f); return -1; }
    }
    fclose(f);
    return 0;
}

int generar_siguiente_id(void) {
    return siguienteId++;
}

int agregar_vehiculo(const Vehiculo *v) {
    if (!v) return -1;
    if (numVehiculos >= MAX_VEHICULOS) return -1;
    Vehiculo copia = *v;
    if (copia.id > 0) {
        /* usuario proporcionó id: validar unicidad */
        if (!validar_id_unico_vehiculo(copia.id)) return -1;
    } else {
        copia.id = generar_siguiente_id();
    }
    copia.marca[sizeof(copia.marca)-1] = '\0';
    copia.modelo[sizeof(copia.modelo)-1] = '\0';
    copia.disponible = 1;
    inventario[numVehiculos++] = copia;
    return copia.id;
}

int buscar_vehiculo_por_id(int id) {
    for (int i = 0; i < numVehiculos; ++i) {
        if (inventario[i].id == id) return i;
    }
    return -1;
}

const Vehiculo *obtener_vehiculo_por_id(int id) {
    int idx = buscar_vehiculo_por_id(id);
    if (idx < 0) return NULL;
    return &inventario[idx];
}

int validar_id_unico_vehiculo(int id) {
    if (id <= 0) return 0;
    for (int i = 0; i < numVehiculos; ++i) {
        if (inventario[i].id == id) return 0; /* no es único */
    }
    return 1; /* único */
}

void trim_inplace(char *s) {
    if (!s) return;
    /* trim leading */
    char *start = s;
    while (*start && (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n')) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
    /* trim trailing */
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == ' ' || s[len-1] == '\t' || s[len-1] == '\r' || s[len-1] == '\n')) {
        s[len-1] = '\0';
        len--;
    }
}

int eliminar_vehiculo(int id) {
    int idx = buscar_vehiculo_por_id(id);
    if (idx < 0) return -1;
    /* mover último a idx */
    inventario[idx] = inventario[numVehiculos-1];
    numVehiculos--;
    return 0;
}

int vender_vehiculo(int id) {
    int idx = buscar_vehiculo_por_id(id);
    if (idx < 0) return -1;
    inventario[idx].disponible = 0;
    return 0;
}

int actualizar_vehiculo(int id, const Vehiculo *nuevo) {
    int idx = buscar_vehiculo_por_id(id);
    if (idx < 0 || !nuevo) return -1;
    /* conserva id y disponible; actualiza demás campos */
    Vehiculo tmp = *nuevo;
    tmp.id = inventario[idx].id;
    tmp.disponible = inventario[idx].disponible;
    inventario[idx] = tmp;
    return 0;
}

void listar_vehiculos(void (*callback)(const Vehiculo *)) {
    if (!callback) return;
    for (int i = 0; i < numVehiculos; ++i) {
        if (inventario[i].disponible) callback(&inventario[i]);
    }
}

void buscar_por_marca(const char *marca, void (*callback)(const Vehiculo *)) {
    if (!marca || !callback) return;
    for (int i = 0; i < numVehiculos; ++i) {
        if (inventario[i].disponible && strstr(inventario[i].marca, marca) != NULL) {
            callback(&inventario[i]);
        }
    }
}

void buscar_por_anio(int anio_min, int anio_max, void (*callback)(const Vehiculo *)) {
    if (!callback) return;
    for (int i = 0; i < numVehiculos; ++i) {
        if (!inventario[i].disponible) continue;
        if (inventario[i].anio >= anio_min && inventario[i].anio <= anio_max) callback(&inventario[i]);
    }
}

void buscar_vehiculos_avanzada(const char *marca, const char *modelo, float presupuesto_max, char estado, void (*callback)(const Vehiculo *)) {
    if (!callback) return;
    for (int i = 0; i < numVehiculos; ++i) {
        const Vehiculo *v = &inventario[i];
        if (!v->disponible) continue;
        /* Filtrar por marca si se proporcionó */
        if (marca && marca[0] != '\0') {
            if (strstr(v->marca, marca) == NULL) continue;
        }
        /* Filtrar por modelo si se proporcionó */
        if (modelo && modelo[0] != '\0') {
            if (strstr(v->modelo, modelo) == NULL) continue;
        }
        /* Filtrar por presupuesto (máximo) si > 0 */
        if (presupuesto_max > 0.0f) {
            if (v->precio > presupuesto_max) continue;
        }
        /* Filtrar por estado si es 'N' o 'U' */
        if (estado == 'N' || estado == 'U') {
            if (v->estado != estado) continue;
        }
        callback(v);
    }
}

void imprimir_vehiculo(const Vehiculo *v) {
    if (!v) return;
    printf("ID:%d | Marca:%s | Modelo:%s | Año:%d | Precio:%.2f | Estado:%c | Disponible:%s\n",
           v->id, v->marca, v->modelo, v->anio, v->precio, v->estado, v->disponible ? "Si" : "No");
}

/* Clientes */
int cargar_clientes(const char *ruta) {
    FILE *f = fopen(ruta, "rb");
    if (!f) { numClientes = 0; return -1; }
    uint32_t count = 0;
    if (fread(&count, sizeof(count), 1, f) != 1) { fclose(f); numClientes = 0; return -1; }
    if (count > MAX_CLIENTES) { fclose(f); numClientes = 0; return -1; }
    if (fread(clientes, sizeof(Cliente), count, f) != count) { fclose(f); numClientes = 0; return -1; }
    numClientes = (int)count;
    fclose(f);
    return 0;
}

int guardar_clientes(const char *ruta) {
    FILE *f = fopen(ruta, "wb");
    if (!f) return -1;
    uint32_t count = (uint32_t)numClientes;
    if (fwrite(&count, sizeof(count), 1, f) != 1) { fclose(f); return -1; }
    if (count > 0) {
        if (fwrite(clientes, sizeof(Cliente), count, f) != count) { fclose(f); return -1; }
    }
    fclose(f);
    return 0;
}

int validar_id_unico_cliente(int id) {
    if (id <= 0) return 0;
    for (int i = 0; i < numClientes; ++i) if (clientes[i].id == id) return 0;
    return 1;
}

int agregar_cliente(const Cliente *c) {
    if (!c) return -1;
    if (numClientes >= MAX_CLIENTES) return -1;
    if (c->id <= 0) return -1;
    if (!validar_id_unico_cliente(c->id)) return -1;
    Cliente copia = *c;
    copia.nombre[sizeof(copia.nombre)-1] = '\0';
    copia.apellido[sizeof(copia.apellido)-1] = '\0';
    copia.dni[sizeof(copia.dni)-1] = '\0';
    copia.telefono[sizeof(copia.telefono)-1] = '\0';
    clientes[numClientes++] = copia;
    return copia.id;
}

int buscar_cliente_por_id(int id) {
    for (int i = 0; i < numClientes; ++i) if (clientes[i].id == id) return i;
    return -1;
}

void listar_clientes(void (*callback)(const Cliente *)) {
    if (!callback) return;
    for (int i = 0; i < numClientes; ++i) callback(&clientes[i]);
}

void imprimir_cliente(const Cliente *c) {
    if (!c) return;
    printf("ID:%d | %s %s | DNI:%s | Tel:%s | Presupuesto:%.2f\n",
           c->id, c->nombre, c->apellido, c->dni, c->telefono, c->presupuesto);
}

/* Ventas */
int cargar_ventas(const char *ruta) {
    FILE *f = fopen(ruta, "rb");
    if (!f) { numVentas = 0; return -1; }
    uint32_t count = 0;
    if (fread(&count, sizeof(count), 1, f) != 1) { fclose(f); numVentas = 0; return -1; }
    if (count > MAX_VENTAS) { fclose(f); numVentas = 0; return -1; }
    if (fread(ventas, sizeof(Venta), count, f) != count) { fclose(f); numVentas = 0; return -1; }
    numVentas = (int)count;
    fclose(f);
    return 0;
}

int guardar_ventas(const char *ruta) {
    FILE *f = fopen(ruta, "wb");
    if (!f) return -1;
    uint32_t count = (uint32_t)numVentas;
    if (fwrite(&count, sizeof(count), 1, f) != 1) { fclose(f); return -1; }
    if (count > 0) {
        if (fwrite(ventas, sizeof(Venta), count, f) != count) { fclose(f); return -1; }
    }
    fclose(f);
    return 0;
}

int validar_id_unico_venta(int id) {
    if (id <= 0) return 0;
    for (int i = 0; i < numVentas; ++i) if (ventas[i].id == id) return 0;
    return 1;
}

int buscar_venta_por_id(int id) {
    for (int i = 0; i < numVentas; ++i) if (ventas[i].id == id) return i;
    return -1;
}

int registrar_venta(const Venta *v) {
    if (!v) return -1;
    if (numVentas >= MAX_VENTAS) return -1;
    if (v->id <= 0) return -1;
    if (!validar_id_unico_venta(v->id)) return -1;
    int idxVeh = buscar_vehiculo_por_id(v->id_vehiculo);
    if (idxVeh < 0) return -1;
    if (!inventario[idxVeh].disponible) return -1;
    int idxCli = buscar_cliente_por_id(v->id_cliente);
    if (idxCli < 0) return -1;
    /* consumir vehículo */
    inventario[idxVeh].disponible = 0;
    Venta copia = *v;
    copia.fecha[sizeof(copia.fecha)-1] = '\0';
    copia.vendedor[sizeof(copia.vendedor)-1] = '\0';
    if (copia.comision < 0.0) copia.comision = 0.0;
    ventas[numVentas++] = copia;
    return copia.id;
}

void listar_ventas(void (*callback)(const Venta *)) {
    if (!callback) return;
    for (int i = 0; i < numVentas; ++i) callback(&ventas[i]);
}

void imprimir_venta(const Venta *v) {
    if (!v) return;
    printf("Venta ID:%d | Veh:%d | Cliente:%d | Precio:%.2f | Fecha:%s | Vendedor:%s | Comision:%.2f\n",
           v->id, v->id_vehiculo, v->id_cliente, v->precio_final, v->fecha, v->vendedor, v->comision);
}
