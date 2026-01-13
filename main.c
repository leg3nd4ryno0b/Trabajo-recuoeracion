#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"

char usuarioVendedor[MAX_USUARIO];

void limpiarPantalla() {
    system("cls");
}

void pausa() {
    printf("\nPresione Enter para continuar...");
    getchar();
}

void menuPrincipal() {
    printf("\n");
    printf("====================================\n");
    printf("   SISTEMA DE FACTURACION GENERICO  \n");
    printf("====================================\n");
    printf("1. Gestionar Clientes\n");
    printf("2. Gestionar Inventario\n");
    printf("3. Gestionar Facturas\n");
    printf("4. Reportes\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

void menuClientes() {
    printf("\n======== GESTION DE CLIENTES ========\n");
    printf("1. Registrar cliente\n");
    printf("2. Mostrar informacion del cliente\n");
    printf("3. Actualizar cliente\n");
    printf("4. Eliminar cliente\n");
    printf("5. Listar todos los clientes\n");
    printf("6. Volver\n");
    printf("Seleccione una opcion: ");
}

void menuInventario() {
    printf("\n======== GESTION DE INVENTARIO ========\n");
    printf("1. Registrar producto\n");
    printf("2. Buscar producto\n");
    printf("3. Actualizar producto\n");
    printf("4. Eliminar producto\n");
    printf("5. Listar todos los productos\n");
    printf("6. Volver\n");
    printf("Seleccione una opcion: ");
}

void menuFacturas() {
    printf("\n======== GESTION DE FACTURAS ========\n");
    printf("1. Crear factura\n");
    printf("2. Buscar factura\n");
    printf("3. Listar facturas\n");
    printf("4. Marcar factura como pagada\n");
    printf("5. Cancelar factura\n");
    printf("6. Volver\n");
    printf("Seleccione una opcion: ");
}

void menuReportes() {
    printf("\n======== REPORTES ========\n");
    printf("1. Reporte de facturas\n");
    printf("2. Facturas por cliente\n");
    printf("3. Volver\n");
    printf("Seleccione una opcion: ");
}

void procesarClientes() {
    int opcion;
    
    while (1) {
        limpiarPantalla();
        menuClientes();
        
        if (!validarEntero(&opcion)) {
            printf("Error: Debe ingresar un numero valido.\n");
            pausa();
            continue;
        }
        
        switch (opcion) {
            case 1: {
                Cliente cliente;
                printf("\nIngrese nombre: ");
                fgets(cliente.nombre, MAX_NOMBRE, stdin);
                cliente.nombre[strcspn(cliente.nombre, "\n")] = 0;
                
                if (strlen(cliente.nombre) == 0) {
                    printf("Error: El nombre no puede estar vacio.\n");
                    pausa();
                    break;
                }
                
                int cedulaValida = 0;
                while (!cedulaValida) {
                    printf("Ingrese numero de cedula: ");
                    fgets(cliente.cedula, MAX_CEDULA, stdin);
                    cliente.cedula[strcspn(cliente.cedula, "\n")] = 0;
                    
                    if (!validarCedula(cliente.cedula)) {
                        printf("Error: La cedula solo debe contener numeros.\n");
                    } else {
                        cedulaValida = 1;
                    }
                }
                
                printf("Ingrese direccion (OPCIONAL, presione Enter para omitir): ");
                fgets(cliente.direccion, MAX_DIRECCION, stdin);
                cliente.direccion[strcspn(cliente.direccion, "\n")] = 0;
                
                printf("Ingrese telefono (OPCIONAL, presione Enter para omitir): ");
                fgets(cliente.telefono, MAX_TELEFONO, stdin);
                cliente.telefono[strcspn(cliente.telefono, "\n")] = 0;
                
                printf("Ingrese email (OPCIONAL, presione Enter para omitir): ");
                fgets(cliente.email, MAX_EMAIL, stdin);
                cliente.email[strcspn(cliente.email, "\n")] = 0;
                
                registrarCliente(cliente);
                pausa();
                break;
            }
            
            case 2: {
                if (cuentaClientes() == 0) {
                    printf("Error: No hay clientes registrados aun.\n");
                    pausa();
                    break;
                }
                
                listarClientes();
                
                int id;
                printf("\nIngrese ID del cliente para ver detalles: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Cliente cliente = buscarClientePorId(id);
                if (cliente.id == 0) {
                    printf("Cliente no encontrado.\n");
                } else {
                    printf("\n===== DATOS DEL CLIENTE =====\n");
                    printf("ID: %d\n", cliente.id);
                    printf("Nombre: %s\n", cliente.nombre);
                    printf("Cedula: %s\n", cliente.cedula);
                    printf("Direccion: %s\n", cliente.direccion);
                    printf("Telefono: %s\n", cliente.telefono);
                    printf("Email: %s\n", cliente.email);
                    printf("Deuda Total: $%.2f\n", cliente.deuda);
                }
                pausa();
                break;
            }
            
            case 3: {
                if (cuentaClientes() == 0) {
                    printf("Error: No hay clientes registrados aun.\n");
                    pausa();
                    break;
                }
                
                int id;
                printf("\nIngrese ID del cliente a actualizar: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Cliente cliente = buscarClientePorId(id);
                if (cliente.id == 0) {
                    printf("Cliente no encontrado.\n");
                } else {
                    printf("\nActualizando cliente %s:\n", cliente.nombre);
                    
                    printf("Ingrese nuevo nombre (actual: %s): ", cliente.nombre);
                    fgets(cliente.nombre, MAX_NOMBRE, stdin);
                    cliente.nombre[strcspn(cliente.nombre, "\n")] = 0;
                    
                    int cedulaValida = 0;
                    while (!cedulaValida) {
                        printf("Ingrese nueva cedula (actual: %s): ", cliente.cedula);
                        fgets(cliente.cedula, MAX_CEDULA, stdin);
                        cliente.cedula[strcspn(cliente.cedula, "\n")] = 0;
                        
                        if (!validarCedula(cliente.cedula)) {
                            printf("Error: La cedula solo debe contener numeros.\n");
                        } else {
                            cedulaValida = 1;
                        }
                    }
                    
                    printf("Ingrese nueva direccion (actual: %s): ", cliente.direccion);
                    fgets(cliente.direccion, MAX_DIRECCION, stdin);
                    cliente.direccion[strcspn(cliente.direccion, "\n")] = 0;
                    
                    printf("Ingrese nuevo telefono (actual: %s): ", cliente.telefono);
                    fgets(cliente.telefono, MAX_TELEFONO, stdin);
                    cliente.telefono[strcspn(cliente.telefono, "\n")] = 0;
                    
                    printf("Ingrese nuevo email (actual: %s): ", cliente.email);
                    fgets(cliente.email, MAX_EMAIL, stdin);
                    cliente.email[strcspn(cliente.email, "\n")] = 0;
                    
                    char confirmacion;
                    printf("\nEsta seguro de actualizar este cliente? (S/N): ");
                    scanf("%c", &confirmacion);
                    getchar();
                    
                    if (confirmacion == 'S' || confirmacion == 's') {
                        actualizarCliente(cliente);
                    } else {
                        printf("Actualizacion cancelada.\n");
                    }
                }
                pausa();
                break;
            }
            
            case 4: {
                if (cuentaClientes() == 0) {
                    printf("Error: No hay clientes registrados aun.\n");
                    pausa();
                    break;
                }
                
                int id;
                printf("\nIngrese ID del cliente a eliminar: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Cliente cliente = buscarClientePorId(id);
                if (cliente.id == 0) {
                    printf("Cliente no encontrado.\n");
                } else {
                    printf("\nCliente a eliminar: %s (Cedula: %s)\n", cliente.nombre, cliente.cedula);
                    char confirmacion;
                    printf("Esta seguro de eliminar este cliente? (S/N): ");
                    scanf("%c", &confirmacion);
                    getchar();
                    
                    if (confirmacion == 'S' || confirmacion == 's') {
                        eliminarCliente(id);
                    } else {
                        printf("Eliminacion cancelada.\n");
                    }
                }
                pausa();
                break;
            }
            
            case 5: {
                if (cuentaClientes() == 0) {
                    printf("No hay clientes registrados.\n");
                } else {
                    listarClientes();
                }
                pausa();
                break;
            }
            
            case 6:
                return;
                
            default:
                printf("Opcion invalida. Por favor, ingrese una opcion valida (1-6).\n");
                pausa();
        }
    }
}

void procesarInventario() {
    int opcion;
    
    while (1) {
        limpiarPantalla();
        menuInventario();
        
        if (!validarEntero(&opcion)) {
            printf("Error: Debe ingresar un numero valido.\n");
            pausa();
            continue;
        }
        
        switch (opcion) {
            case 1: {
                Producto producto;
                printf("\nIngrese nombre del producto: ");
                fgets(producto.nombre, MAX_NOMBRE, stdin);
                producto.nombre[strcspn(producto.nombre, "\n")] = 0;
                
                if (strlen(producto.nombre) == 0) {
                    printf("Error: El nombre no puede estar vacio.\n");
                    pausa();
                    break;
                }
                
                printf("Ingrese descripcion: ");
                fgets(producto.descripcion, MAX_NOMBRE, stdin);
                producto.descripcion[strcspn(producto.descripcion, "\n")] = 0;
                
                printf("Ingrese precio unitario: $");
                if (!validarFlotante(&producto.precioUnitario) || producto.precioUnitario < 0) {
                    printf("Error: Debe ingresar un precio valido (mayor a 0).\n");
                    pausa();
                    break;
                }
                
                printf("Ingrese cantidad: ");
                if (!validarEntero(&producto.cantidad) || producto.cantidad < 0) {
                    printf("Error: Debe ingresar una cantidad valida (mayor a 0).\n");
                    pausa();
                    break;
                }
                
                registrarProducto(producto);
                pausa();
                break;
            }
            
            case 2: {
                int id;
                printf("\nIngrese ID del producto: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Producto producto = buscarProductoPorId(id);
                if (producto.id == 0) {
                    printf("Producto no encontrado.\n");
                } else {
                    printf("\n===== DATOS DEL PRODUCTO =====\n");
                    printf("ID: %d\n", producto.id);
                    printf("Nombre: %s\n", producto.nombre);
                    printf("Descripcion: %s\n", producto.descripcion);
                    printf("Precio unitario: $%.2f\n", producto.precioUnitario);
                    printf("Cantidad disponible: %d\n", producto.cantidad);
                }
                pausa();
                break;
            }
            
            case 3: {
                int id;
                printf("\nIngrese ID del producto a actualizar: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Producto producto = buscarProductoPorId(id);
                if (producto.id == 0) {
                    printf("Producto no encontrado.\n");
                } else {
                    printf("\nActualizando producto %s:\n", producto.nombre);
                    
                    printf("Ingrese nuevo nombre (actual: %s): ", producto.nombre);
                    fgets(producto.nombre, MAX_NOMBRE, stdin);
                    producto.nombre[strcspn(producto.nombre, "\n")] = 0;
                    
                    printf("Ingrese nueva descripcion (actual: %s): ", producto.descripcion);
                    fgets(producto.descripcion, MAX_NOMBRE, stdin);
                    producto.descripcion[strcspn(producto.descripcion, "\n")] = 0;
                    
                    printf("Ingrese nuevo precio unitario (actual: $%.2f): ", producto.precioUnitario);
                    if (!validarFlotante(&producto.precioUnitario)) {
                        printf("Error: Precio invalido.\n");
                        pausa();
                        break;
                    }
                    
                    printf("Ingrese nueva cantidad (actual: %d): ", producto.cantidad);
                    if (!validarEntero(&producto.cantidad)) {
                        printf("Error: Cantidad invalida.\n");
                        pausa();
                        break;
                    }
                    
                    char confirmacion;
                    printf("\nEsta seguro de actualizar este producto? (S/N): ");
                    scanf("%c", &confirmacion);
                    getchar();
                    
                    if (confirmacion == 'S' || confirmacion == 's') {
                        actualizarProducto(producto);
                    } else {
                        printf("Actualizacion cancelada.\n");
                    }
                }
                pausa();
                break;
            }
            
            case 4: {
                int id;
                printf("\nIngrese ID del producto a eliminar: ");
                if (!validarEntero(&id)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Producto producto = buscarProductoPorId(id);
                if (producto.id == 0) {
                    printf("Producto no encontrado.\n");
                } else {
                    printf("\nProducto a eliminar: %s\n", producto.nombre);
                    char confirmacion;
                    printf("Esta seguro de eliminar este producto? (S/N): ");
                    scanf("%c", &confirmacion);
                    getchar();
                    
                    if (confirmacion == 'S' || confirmacion == 's') {
                        eliminarProducto(id);
                    } else {
                        printf("Eliminacion cancelada.\n");
                    }
                }
                pausa();
                break;
            }
            
            case 5: {
                listarProductos();
                pausa();
                break;
            }
            
            case 6:
                return;
                
            default:
                printf("Opcion invalida. Por favor, ingrese una opcion valida (1-6).\n");
                pausa();
        }
    }
}

void procesarFacturas() {
    int opcion;
    
    while (1) {
        limpiarPantalla();
        menuFacturas();
        
        if (!validarEntero(&opcion)) {
            printf("Error: Debe ingresar un numero valido.\n");
            pausa();
            continue;
        }
        
        switch (opcion) {
            case 1: {
                if (cuentaClientes() == 0) {
                    printf("Error: No hay clientes registrados aun.\n");
                    pausa();
                    break;
                }
                
                int idCliente;
                printf("\nIngrese ID del cliente: ");
                if (!validarEntero(&idCliente)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Cliente cliente = buscarClientePorId(idCliente);
                if (cliente.id == 0) {
                    printf("Cliente no encontrado.\n");
                    pausa();
                    break;
                }
                
                Factura factura;
                factura.idCliente = idCliente;
                factura.cantidadItems = 0;
                factura.subtotal = 0;
                
                printf("\n===== CREANDO FACTURA PARA: %s =====\n", cliente.nombre);
                
                while (factura.cantidadItems < MAX_ITEMS_FACTURA) {
                    int idProducto;
                    printf("\nIngrese ID del producto (0 para terminar): ");
                    if (!validarEntero(&idProducto)) {
                        printf("Error: Debe ingresar un numero valido.\n");
                        continue;
                    }
                    
                    if (idProducto == 0) break;
                    
                    Producto producto = buscarProductoPorId(idProducto);
                    if (producto.id == 0) {
                        printf("Producto no encontrado.\n");
                        continue;
                    }
                    
                    printf("Producto: %s - Disponible: %d unidades\n", producto.nombre, producto.cantidad);
                    printf("Ingrese cantidad: ");
                    int cantidad;
                    if (!validarEntero(&cantidad) || cantidad <= 0) {
                        printf("Error: Debe ingresar una cantidad valida.\n");
                        continue;
                    }
                    
                    if (cantidad > producto.cantidad) {
                        printf("Stock insuficiente.\n");
                        continue;
                    }
                    
                    factura.items[factura.cantidadItems].idProducto = idProducto;
                    factura.items[factura.cantidadItems].cantidad = cantidad;
                    factura.items[factura.cantidadItems].precioUnitario = producto.precioUnitario;
                    factura.items[factura.cantidadItems].subtotal = cantidad * producto.precioUnitario;
                    
                    factura.cantidadItems++;
                    printf("Articulo agregado.\n");
                }
                
                if (factura.cantidadItems > 0) {
                    int numeroFactura = registrarFactura(factura);
                    Factura facturaGuardada = buscarFacturaPorNumero(numeroFactura);
                    imprimirFactura(facturaGuardada, usuarioVendedor);
                    
                    char pagarAhora;
                    printf("\nDesea marcar esta factura como pagada ahora? (S/N): ");
                    scanf("%c", &pagarAhora);
                    getchar();
                    
                    if (pagarAhora == 'S' || pagarAhora == 's') {
                        pagarFactura(numeroFactura);
                        Factura facturaActualizada = buscarFacturaPorNumero(numeroFactura);
                        imprimirFactura(facturaActualizada, usuarioVendedor);
                    }
                } else {
                    printf("Factura sin articulos.\n");
                }
                pausa();
                break;
            }
            
            case 2: {
                int numero;
                printf("\nIngrese numero de factura: ");
                if (!validarEntero(&numero)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                Factura factura = buscarFacturaPorNumero(numero);
                if (factura.numeroFactura == 0) {
                    printf("Factura no encontrada.\n");
                } else {
                    imprimirFactura(factura, usuarioVendedor);
                }
                pausa();
                break;
            }
            
            case 3: {
                listarFacturas();
                pausa();
                break;
            }
            
            case 4: {
                int numero;
                printf("\nIngrese numero de factura a pagar: ");
                if (!validarEntero(&numero)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                pagarFactura(numero);
                pausa();
                break;
            }
            
            case 5: {
                int numero;
                printf("\nIngrese numero de factura a cancelar: ");
                if (!validarEntero(&numero)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                char confirmacion;
                printf("Esta seguro de cancelar la factura? (S/N): ");
                scanf("%c", &confirmacion);
                getchar();
                
                if (confirmacion == 'S' || confirmacion == 's') {
                    cancelarFactura(numero);
                }
                pausa();
                break;
            }
            
            case 6:
                return;
                
            default:
                printf("Opcion invalida. Por favor, ingrese una opcion valida (1-6).\n");
                pausa();
        }
    }
}

void procesarReportes() {
    int opcion;
    
    while (1) {
        limpiarPantalla();
        menuReportes();
        
        if (!validarEntero(&opcion)) {
            printf("Error: Debe ingresar un numero valido.\n");
            pausa();
            continue;
        }
        
        switch (opcion) {
            case 1: {
                generarReporteFacturas();
                pausa();
                break;
            }
            
            case 2: {
                if (cuentaClientes() == 0) {
                    printf("Error: No hay clientes registrados aun.\n");
                    pausa();
                    break;
                }
                
                int idCliente;
                printf("\nIngrese ID del cliente: ");
                if (!validarEntero(&idCliente)) {
                    printf("Error: Debe ingresar un numero valido.\n");
                    pausa();
                    break;
                }
                
                listarFacturasCliente(idCliente);
                pausa();
                break;
            }
            
            case 3:
                return;
                
            default:
                printf("Opcion invalida. Por favor, ingrese una opcion valida (1-3).\n");
                pausa();
        }
    }
}

int main() {
    int opcion;
    
    limpiarPantalla();
    printf("\n========================================\n");
    printf("   SISTEMA DE FACTURACION GENERICO  \n");
    printf("========================================\n\n");
    printf("Bienvenido! Por favor, ingrese su nombre:\n");
    printf("Nombre: ");
    fgets(usuarioVendedor, MAX_USUARIO, stdin);
    usuarioVendedor[strcspn(usuarioVendedor, "\n")] = 0;
    
    while (strlen(usuarioVendedor) == 0) {
        printf("Error: El nombre no puede estar vacio.\n");
        printf("Nombre: ");
        fgets(usuarioVendedor, MAX_USUARIO, stdin);
        usuarioVendedor[strcspn(usuarioVendedor, "\n")] = 0;
    }
    
    while (1) {
        limpiarPantalla();
        menuPrincipal();
        
        if (!validarEntero(&opcion)) {
            printf("Error: Debe ingresar un numero valido.\n");
            pausa();
            continue;
        }
        
        switch (opcion) {
            case 1:
                procesarClientes();
                break;
            case 2:
                procesarInventario();
                break;
            case 3:
                procesarFacturas();
                break;
            case 4:
                procesarReportes();
                break;
            case 5:
                printf("Gracias por usar el sistema de facturacion. Adios!\n");
                return 0;
            default:
                printf("Opcion invalida. Por favor, ingrese una opcion valida (1-5).\n");
                pausa();
        }
    }
    
    return 0;
}
