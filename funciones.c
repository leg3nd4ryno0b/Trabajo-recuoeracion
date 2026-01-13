#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "funciones.h"

// ============= FUNCIONES CLIENTES =============

int obtenerProximoIdCliente() {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "rb");
    int proximoId = 1;
    
    if (archivo != NULL) {
        Cliente cliente;
        while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
            if (cliente.id >= proximoId) {
                proximoId = cliente.id + 1;
            }
        }
        fclose(archivo);
    }
    return proximoId;
}

int registrarCliente(Cliente cliente) {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "ab");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de clientes.\n");
        return 0;
    }
    
    cliente.id = obtenerProximoIdCliente();
    cliente.deuda = 0;
    
    if (fwrite(&cliente, sizeof(Cliente), 1, archivo) == 1) {
        printf("Cliente registrado exitosamente con ID: %d\n", cliente.id);
        fclose(archivo);
        return cliente.id;
    } else {
        printf("Error: No se pudo registrar el cliente.\n");
        fclose(archivo);
        return 0;
    }
}

Cliente buscarClientePorId(int id) {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "rb");
    Cliente cliente;
    Cliente clienteVacio = {0};
    
    if (archivo == NULL) {
        return clienteVacio;
    }
    
    while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
        if (cliente.id == id) {
            fclose(archivo);
            return cliente;
        }
    }
    
    fclose(archivo);
    return clienteVacio;
}

int actualizarCliente(Cliente clienteActualizado) {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "r+b");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de clientes.\n");
        return 0;
    }
    
    Cliente cliente;
    long posicion;
    int encontrado = 0;
    
    while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
        if (cliente.id == clienteActualizado.id) {
            posicion = ftell(archivo) - sizeof(Cliente);
            fseek(archivo, posicion, SEEK_SET);
            
            if (fwrite(&clienteActualizado, sizeof(Cliente), 1, archivo) == 1) {
                printf("Cliente actualizado exitosamente.\n");
                encontrado = 1;
            }
            break;
        }
    }
    
    fclose(archivo);
    
    if (!encontrado) {
        printf("Error: Cliente no encontrado.\n");
    }
    
    return encontrado;
}

int eliminarCliente(int id) {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "rb");
    FILE *temporal = fopen("temp_clientes.dat", "wb");
    
    if (archivo == NULL || temporal == NULL) {
        printf("Error: No se pudo abrir los archivos.\n");
        return 0;
    }
    
    Cliente cliente;
    int eliminado = 0;
    
    while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
        if (cliente.id != id) {
            fwrite(&cliente, sizeof(Cliente), 1, temporal);
        } else {
            eliminado = 1;
        }
    }
    
    fclose(archivo);
    fclose(temporal);
    
    if (eliminado) {
        remove(ARCHIVO_CLIENTES);
        rename("temp_clientes.dat", ARCHIVO_CLIENTES);
        printf("Cliente eliminado exitosamente.\n");
    } else {
        remove("temp_clientes.dat");
        printf("Error: Cliente no encontrado.\n");
    }
    
    return eliminado;
}

void listarClientes() {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "rb");
    
    if (archivo == NULL) {
        printf("No hay clientes registrados.\n");
        return;
    }
    
    Cliente cliente;
    printf("\n========== LISTA DE CLIENTES ==========\n");
    printf("%-5s %-20s %-15s %-20s %-10s\n", "ID", "NOMBRE", "CEDULA", "TELEFONO", "DEUDA");
    printf("========================================\n");
    
    int contador = 0;
    while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
        printf("%-5d %-20s %-15s %-20s $%.2f\n", 
               cliente.id, cliente.nombre, cliente.cedula, cliente.telefono, cliente.deuda);
        contador++;
    }
    
    if (contador == 0) {
        printf("No hay clientes registrados.\n");
    }
    
    fclose(archivo);
}

// ============= FUNCIONES INVENTARIO =============

int obtenerProximoIdProducto() {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "rb");
    int proximoId = 1;
    
    if (archivo != NULL) {
        Producto producto;
        while (fread(&producto, sizeof(Producto), 1, archivo)) {
            if (producto.id >= proximoId) {
                proximoId = producto.id + 1;
            }
        }
        fclose(archivo);
    }
    return proximoId;
}

int registrarProducto(Producto producto) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "ab");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de inventario.\n");
        return 0;
    }
    
    producto.id = obtenerProximoIdProducto();
    
    if (fwrite(&producto, sizeof(Producto), 1, archivo) == 1) {
        printf("Producto registrado exitosamente con ID: %d\n", producto.id);
        fclose(archivo);
        return producto.id;
    } else {
        printf("Error: No se pudo registrar el producto.\n");
        fclose(archivo);
        return 0;
    }
}

Producto buscarProductoPorId(int id) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "rb");
    Producto producto;
    Producto productoVacio = {0};
    
    if (archivo == NULL) {
        return productoVacio;
    }
    
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        if (producto.id == id) {
            fclose(archivo);
            return producto;
        }
    }
    
    fclose(archivo);
    return productoVacio;
}

int actualizarProducto(Producto productoActualizado) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "r+b");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de inventario.\n");
        return 0;
    }
    
    Producto producto;
    long posicion;
    int encontrado = 0;
    
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        if (producto.id == productoActualizado.id) {
            posicion = ftell(archivo) - sizeof(Producto);
            fseek(archivo, posicion, SEEK_SET);
            
            if (fwrite(&productoActualizado, sizeof(Producto), 1, archivo) == 1) {
                printf("Producto actualizado exitosamente.\n");
                encontrado = 1;
            }
            break;
        }
    }
    
    fclose(archivo);
    
    if (!encontrado) {
        printf("Error: Producto no encontrado.\n");
    }
    
    return encontrado;
}

int eliminarProducto(int id) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "rb");
    FILE *temporal = fopen("temp_inventario.dat", "wb");
    
    if (archivo == NULL || temporal == NULL) {
        printf("Error: No se pudo abrir los archivos.\n");
        return 0;
    }
    
    Producto producto;
    int eliminado = 0;
    
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        if (producto.id != id) {
            fwrite(&producto, sizeof(Producto), 1, temporal);
        } else {
            eliminado = 1;
        }
    }
    
    fclose(archivo);
    fclose(temporal);
    
    if (eliminado) {
        remove(ARCHIVO_INVENTARIO);
        rename("temp_inventario.dat", ARCHIVO_INVENTARIO);
        printf("Producto eliminado exitosamente.\n");
    } else {
        remove("temp_inventario.dat");
        printf("Error: Producto no encontrado.\n");
    }
    
    return eliminado;
}

int restarInventario(int idProducto, int cantidad) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "r+b");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de inventario.\n");
        return 0;
    }
    
    Producto producto;
    long posicion;
    int encontrado = 0;
    
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        if (producto.id == idProducto) {
            if (producto.cantidad >= cantidad) {
                posicion = ftell(archivo) - sizeof(Producto);
                fseek(archivo, posicion, SEEK_SET);
                
                producto.cantidad -= cantidad;
                fwrite(&producto, sizeof(Producto), 1, archivo);
                encontrado = 1;
            } else {
                printf("Error: Stock insuficiente. Disponible: %d, Solicitado: %d\n", 
                       producto.cantidad, cantidad);
            }
            break;
        }
    }
    
    fclose(archivo);
    return encontrado;
}

int sumarInventario(int idProducto, int cantidad) {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "r+b");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de inventario.\n");
        return 0;
    }
    
    Producto producto;
    long posicion;
    int encontrado = 0;
    
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        if (producto.id == idProducto) {
            posicion = ftell(archivo) - sizeof(Producto);
            fseek(archivo, posicion, SEEK_SET);
            
            producto.cantidad += cantidad;
            fwrite(&producto, sizeof(Producto), 1, archivo);
            encontrado = 1;
            break;
        }
    }
    
    fclose(archivo);
    return encontrado;
}

void listarProductos() {
    FILE *archivo = fopen(ARCHIVO_INVENTARIO, "rb");
    
    if (archivo == NULL) {
        printf("No hay productos registrados.\n");
        return;
    }
    
    Producto producto;
    printf("\n========== INVENTARIO DE PRODUCTOS ==========\n");
    printf("%-5s %-25s %-25s %-12s %-10s\n", "ID", "NOMBRE", "DESCRIPCION", "PRECIO", "CANTIDAD");
    printf("=============================================\n");
    
    int contador = 0;
    while (fread(&producto, sizeof(Producto), 1, archivo)) {
        printf("%-5d %-25s %-25s $%-11.2f %-10d\n", 
               producto.id, producto.nombre, producto.descripcion, 
               producto.precioUnitario, producto.cantidad);
        contador++;
    }
    
    if (contador == 0) {
        printf("No hay productos registrados.\n");
    }
    
    fclose(archivo);
}

// ============= FUNCIONES FACTURAS =============

int obtenerProximoNumeroFactura() {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    int proximoNumero = 1;
    
    if (archivo != NULL) {
        Factura factura;
        while (fread(&factura, sizeof(Factura), 1, archivo)) {
            if (factura.numeroFactura >= proximoNumero) {
                proximoNumero = factura.numeroFactura + 1;
            }
        }
        fclose(archivo);
    }
    return proximoNumero;
}

int registrarFactura(Factura factura) {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "ab");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de facturas.\n");
        return 0;
    }
    
    // Validar cliente
    Cliente cliente = buscarClientePorId(factura.idCliente);
    if (cliente.id == 0) {
        printf("Error: Cliente no encontrado.\n");
        fclose(archivo);
        return 0;
    }
    
    factura.numeroFactura = obtenerProximoNumeroFactura();
    factura.fecha = time(NULL);
    factura.pagada = 0;
    
    // Calcular totales y restar inventario
    factura.subtotal = 0;
    for (int i = 0; i < factura.cantidadItems; i++) {
        factura.items[i].subtotal = factura.items[i].cantidad * factura.items[i].precioUnitario;
        factura.subtotal += factura.items[i].subtotal;
        
        // Restar del inventario
        if (!restarInventario(factura.items[i].idProducto, factura.items[i].cantidad)) {
            printf("Error: No se pudo actualizar el inventario.\n");
            fclose(archivo);
            return 0;
        }
    }
    
    factura.impuesto = factura.subtotal * IMPUESTO;
    factura.total = factura.subtotal + factura.impuesto;
    
    // Actualizar deuda del cliente
    cliente.deuda += factura.total;
    actualizarCliente(cliente);
    
    if (fwrite(&factura, sizeof(Factura), 1, archivo) == 1) {
        printf("Factura registrada exitosamente. Numero de factura: %d\n", factura.numeroFactura);
        fclose(archivo);
        return factura.numeroFactura;
    } else {
        printf("Error: No se pudo registrar la factura.\n");
        fclose(archivo);
        return 0;
    }
}

Factura buscarFacturaPorNumero(int numero) {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    Factura factura;
    Factura facturaVacia = {0};
    
    if (archivo == NULL) {
        return facturaVacia;
    }
    
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        if (factura.numeroFactura == numero) {
            fclose(archivo);
            return factura;
        }
    }
    
    fclose(archivo);
    return facturaVacia;
}

void imprimirFactura(Factura factura, const char *vendedor) {
    Cliente cliente = buscarClientePorId(factura.idCliente);
    struct tm *timeinfo = localtime(&factura.fecha);
    char fechaStr[20];
    strftime(fechaStr, sizeof(fechaStr), "%d/%m/%Y %H:%M", timeinfo);
    
    printf("\n");
    printf("========================================\n");
    printf("         FACTURA #%d\n", factura.numeroFactura);
    printf("========================================\n");
    printf("Vendedor: %s\n", vendedor);
    printf("Cliente: %s (ID: %d)\n", cliente.nombre, cliente.id);
    printf("Telefono: %s\n", cliente.telefono);
    printf("Direccion: %s\n", cliente.direccion);
    printf("Fecha: %s\n", fechaStr);
    printf("----------------------------------------\n");
    printf("%-5s %-20s %-10s %-10s %-12s\n", "ID", "PRODUCTO", "CANTIDAD", "PRECIO", "SUBTOTAL");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < factura.cantidadItems; i++) {
        Producto producto = buscarProductoPorId(factura.items[i].idProducto);
        printf("%-5d %-20s %-10d $%-9.2f $%.2f\n", 
               producto.id, producto.nombre, factura.items[i].cantidad,
               factura.items[i].precioUnitario, factura.items[i].subtotal);
    }
    
    printf("----------------------------------------\n");
    printf("Subtotal:                        $%.2f\n", factura.subtotal);
    printf("Impuesto (16%%):                 $%.2f\n", factura.impuesto);
    printf("----------------------------------------\n");
    printf("TOTAL:                           $%.2f\n", factura.total);
    printf("Estado: %s\n", factura.pagada ? "PAGADA" : "PENDIENTE");
    printf("========================================\n");
}

void listarFacturas() {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    
    if (archivo == NULL) {
        printf("No hay facturas registradas.\n");
        return;
    }
    
    Factura factura;
    printf("\n========== LISTA DE FACTURAS ==========\n");
    printf("%-8s %-8s %-20s %-12s %-15s %-8s\n", "NUM", "ID CLI", "CLIENTE", "TOTAL", "FECHA", "ESTADO");
    printf("========================================\n");
    
    int contador = 0;
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        Cliente cliente = buscarClientePorId(factura.idCliente);
        struct tm *timeinfo = localtime(&factura.fecha);
        char fechaStr[11];
        strftime(fechaStr, sizeof(fechaStr), "%d/%m/%Y", timeinfo);
        
        printf("%-8d %-8d %-20s $%-11.2f %-15s %s\n", 
               factura.numeroFactura, factura.idCliente, cliente.nombre,
               factura.total, fechaStr, factura.pagada ? "PAGADA" : "PENDIENTE");
        contador++;
    }
    
    if (contador == 0) {
        printf("No hay facturas registradas.\n");
    }
    
    fclose(archivo);
}

void listarFacturasCliente(int idCliente) {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    
    if (archivo == NULL) {
        printf("No hay facturas registradas.\n");
        return;
    }
    
    Factura factura;
    printf("\n========== FACTURAS DEL CLIENTE %d ==========\n", idCliente);
    printf("%-8s %-12s %-15s %-8s\n", "NUM", "TOTAL", "FECHA", "ESTADO");
    printf("==========================================\n");
    
    int contador = 0;
    float deudaTotal = 0;
    
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        if (factura.idCliente == idCliente) {
            struct tm *timeinfo = localtime(&factura.fecha);
            char fechaStr[11];
            strftime(fechaStr, sizeof(fechaStr), "%d/%m/%Y", timeinfo);
            
            printf("%-8d $%-11.2f %-15s %s\n", 
                   factura.numeroFactura, factura.total, fechaStr, 
                   factura.pagada ? "PAGADA" : "PENDIENTE");
            
            if (!factura.pagada) {
                deudaTotal += factura.total;
            }
            contador++;
        }
    }
    
    if (contador == 0) {
        printf("Cliente sin facturas.\n");
    } else {
        printf("==========================================\n");
        printf("Deuda pendiente: $%.2f\n", deudaTotal);
    }
    
    fclose(archivo);
}

void generarReporteFacturas() {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    
    if (archivo == NULL) {
        printf("No hay facturas registradas.\n");
        return;
    }
    
    Factura factura;
    float totalFacturado = 0;
    float totalDeuda = 0;
    float totalPagado = 0;
    int facturasPendientes = 0;
    int facturasPagadas = 0;
    
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        totalFacturado += factura.total;
        
        if (factura.pagada) {
            totalPagado += factura.total;
            facturasPagadas++;
        } else {
            totalDeuda += factura.total;
            facturasPendientes++;
        }
    }
    
    printf("\n========== REPORTE DE FACTURAS ==========\n");
    printf("Total Facturado:          $%.2f\n", totalFacturado);
    printf("Total Pagado:             $%.2f\n", totalPagado);
    printf("Total Deuda:              $%.2f\n", totalDeuda);
    printf("Facturas Pagadas:         %d\n", facturasPagadas);
    printf("Facturas Pendientes:      %d\n", facturasPendientes);
    printf("=========================================\n");
    
    fclose(archivo);
}

int pagarFactura(int numeroFactura) {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "r+b");
    
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de facturas.\n");
        return 0;
    }
    
    Factura factura;
    long posicion;
    int encontrado = 0;
    
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        if (factura.numeroFactura == numeroFactura) {
            if (factura.pagada) {
                printf("Error: La factura ya ha sido pagada.\n");
                fclose(archivo);
                return 0;
            }
            
            posicion = ftell(archivo) - sizeof(Factura);
            fseek(archivo, posicion, SEEK_SET);
            
            factura.pagada = 1;
            fwrite(&factura, sizeof(Factura), 1, archivo);
            
            // Actualizar deuda del cliente
            Cliente cliente = buscarClientePorId(factura.idCliente);
            cliente.deuda -= factura.total;
            actualizarCliente(cliente);
            
            printf("Factura pagada exitosamente.\n");
            encontrado = 1;
            break;
        }
    }
    
    fclose(archivo);
    
    if (!encontrado) {
        printf("Error: Factura no encontrada.\n");
    }
    
    return encontrado;
}

void cancelarFactura(int numeroFactura) {
    FILE *archivo = fopen(ARCHIVO_FACTURAS, "rb");
    FILE *temporal = fopen("temp_facturas.dat", "wb");
    
    if (archivo == NULL || temporal == NULL) {
        printf("Error: No se pudo abrir los archivos.\n");
        return;
    }
    
    Factura factura;
    int encontrada = 0;
    
    while (fread(&factura, sizeof(Factura), 1, archivo)) {
        if (factura.numeroFactura != numeroFactura) {
            fwrite(&factura, sizeof(Factura), 1, temporal);
        } else {
            encontrada = 1;
            
            // Devolver stock y actualizar deuda
            for (int i = 0; i < factura.cantidadItems; i++) {
                sumarInventario(factura.items[i].idProducto, factura.items[i].cantidad);
            }
            
            Cliente cliente = buscarClientePorId(factura.idCliente);
            cliente.deuda -= factura.total;
            actualizarCliente(cliente);
        }
    }
    
    fclose(archivo);
    fclose(temporal);
    
    if (encontrada) {
        remove(ARCHIVO_FACTURAS);
        rename("temp_facturas.dat", ARCHIVO_FACTURAS);
        printf("Factura cancelada y stock restaurado.\n");
    } else {
        remove("temp_facturas.dat");
        printf("Error: Factura no encontrada.\n");
    }
}

// ============= FUNCIONES DE VALIDACION =============

int validarCedula(const char *cedula) {
    if (cedula == NULL || strlen(cedula) == 0) {
        return 0;
    }
    
    for (int i = 0; cedula[i] != '\0'; i++) {
        if (!isdigit(cedula[i])) {
            return 0;
        }
    }
    return 1;
}

int validarEntero(int *valor) {
    int resultado = scanf("%d", valor);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return resultado == 1;
}

int validarFlotante(float *valor) {
    int resultado = scanf("%f", valor);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return resultado == 1;
}

int cuentaClientes() {
    FILE *archivo = fopen(ARCHIVO_CLIENTES, "rb");
    int contador = 0;
    
    if (archivo == NULL) {
        return 0;
    }
    
    Cliente cliente;
    while (fread(&cliente, sizeof(Cliente), 1, archivo)) {
        contador++;
    }
    
    fclose(archivo);
    return contador;
}
