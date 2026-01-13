#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <time.h>

#define MAX_NOMBRE 100
#define MAX_USUARIO 100
#define MAX_DIRECCION 200
#define MAX_TELEFONO 20
#define MAX_EMAIL 100
#define MAX_CEDULA 20
#define MAX_ITEMS_FACTURA 50
#define ARCHIVO_CLIENTES "clientes.dat"
#define ARCHIVO_INVENTARIO "inventario.dat"
#define ARCHIVO_FACTURAS "facturas.dat"
#define IMPUESTO 0.16

// ============= ESTRUCTURAS =============

typedef struct {
    int id;
    char nombre[MAX_NOMBRE];
    char cedula[MAX_CEDULA];
    char direccion[MAX_DIRECCION];
    char telefono[MAX_TELEFONO];
    char email[MAX_EMAIL];
    float deuda;
} Cliente;

typedef struct {
    int id;
    char nombre[MAX_NOMBRE];
    char descripcion[MAX_NOMBRE];
    float precioUnitario;
    int cantidad;
} Producto;

typedef struct {
    int idProducto;
    int cantidad;
    float precioUnitario;
    float subtotal;
} ItemFactura;

typedef struct {
    int numeroFactura;
    int idCliente;
    time_t fecha;
    ItemFactura items[MAX_ITEMS_FACTURA];
    int cantidadItems;
    float subtotal;
    float impuesto;
    float total;
    int pagada;
} Factura;

// ============= FUNCIONES CLIENTES =============

int obtenerProximoIdCliente();
int registrarCliente(Cliente cliente);
Cliente buscarClientePorId(int id);
int actualizarCliente(Cliente cliente);
int eliminarCliente(int id);
void listarClientes();

// ============= FUNCIONES INVENTARIO =============

int obtenerProximoIdProducto();
int registrarProducto(Producto producto);
Producto buscarProductoPorId(int id);
int actualizarProducto(Producto producto);
int eliminarProducto(int id);
int restarInventario(int idProducto, int cantidad);
int sumarInventario(int idProducto, int cantidad);
void listarProductos();

// ============= FUNCIONES FACTURAS =============

int obtenerProximoNumeroFactura();
int registrarFactura(Factura factura);
Factura buscarFacturaPorNumero(int numero);
void imprimirFactura(Factura factura, const char *vendedor);
void listarFacturas();
void listarFacturasCliente(int idCliente);
void generarReporteFacturas();
int pagarFactura(int numeroFactura);
void cancelarFactura(int numeroFactura);

// ============= FUNCIONES DE VALIDACION =============

int validarCedula(const char *cedula);
int validarEntero(int *valor);
int validarFlotante(float *valor);
int cuentaClientes();

#endif
