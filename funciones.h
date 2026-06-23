#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>

#define MAX_VEHICULOS 100
#define ARCHIVO_VEHICULOS "vehiculos.dat"
#define MAX_CLIENTES 100
#define ARCHIVO_CLIENTES "clientes.dat"
#define MAX_VENTAS 200
#define ARCHIVO_VENTAS "ventas.dat"

/* Códigos de retorno */
#define OK 0
#define ERR_IO -1
#define ERR_VALIDACION -2
#define ERR_NO_ENCONTRADO -3
#define ERR_DUPLICADO -4

typedef struct Vehiculo {
    int id;
    char marca[30];
    char modelo[30];
    int anio;
    float precio;
    char estado;       /* 'N' nuevo, 'U' usado */
    int disponible;    /* 1 disponible, 0 vendido */
} Vehiculo;

typedef struct Cliente {
    int id;
    char nombre[64];
    char apellido[64];
    char dni[32];
    char telefono[32];
    double presupuesto;
} Cliente;

typedef struct Venta {
    int id;
    int id_vehiculo;
    int id_cliente;
    double precio_final;
    char fecha[32];
    char vendedor[64];
    double comision;
} Venta;

/* Inicialización y persistencia */
void inicializar_inventario(void);
int cargar_inventario(const char *ruta);
int guardar_inventario(const char *ruta);

/* Operaciones CRUD y utilitarias */
int agregar_vehiculo(const Vehiculo *v);
int buscar_vehiculo_por_id(int id);
const Vehiculo *obtener_vehiculo_por_id(int id);
int eliminar_vehiculo(int id);
int vender_vehiculo(int id);
int actualizar_vehiculo(int id, const Vehiculo *nuevo);
int validar_id_unico_vehiculo(int id);
void trim_inplace(char *s);
/* Clientes */
int cargar_clientes(const char *ruta);
int guardar_clientes(const char *ruta);
int agregar_cliente(const Cliente *c);
int buscar_cliente_por_id(int id);
int validar_id_unico_cliente(int id);
void listar_clientes(void (*callback)(const Cliente *));
void imprimir_cliente(const Cliente *c);
/* Ventas */
int cargar_ventas(const char *ruta);
int guardar_ventas(const char *ruta);
int registrar_venta(const Venta *v);
int buscar_venta_por_id(int id);
int validar_id_unico_venta(int id);
void listar_ventas(void (*callback)(const Venta *));
void imprimir_venta(const Venta *v);
void listar_vehiculos(void (*callback)(const Vehiculo *));
int generar_siguiente_id(void);

/* Búsqueda/filtrado */
void buscar_por_marca(const char *marca, void (*callback)(const Vehiculo *));
void buscar_por_anio(int anio_min, int anio_max, void (*callback)(const Vehiculo *));
void buscar_vehiculos_avanzada(const char *marca, const char *modelo, float presupuesto_max, char estado, void (*callback)(const Vehiculo *));

/* Utilidades */
void imprimir_vehiculo(const Vehiculo *v);

#endif /* FUNCIONES_H */
