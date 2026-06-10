#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <map>
#include <algorithm>
#include <stdexcept>
#include <cstdio>

using namespace std;

// =========================
// STRUCTS BASE DEL PROYECTO
// =========================

struct Producto {
    int id;
    string nombre;
    double precio;
};

struct ItemCarrito {
    Producto producto;
    int cantidad;
};

struct Usuario {
    int id;
    string nombre;
    bool tieneBono;
};

struct Carrito {
    int idCarrito;
    int idUsuario;
    vector<ItemCarrito> items;
    bool pagado;
};

struct OrdenDeCompra {
    int idOrden;
    Usuario usuario;
    vector<ItemCarrito> productos;
    double subtotal;
    double impuestos;
    double envio;
    double descuento;
    double total;
};

struct VentaProducto {
    int idProducto;
    string nombreProducto;
    int cantidadVendida;
    vector<int> ordenes;
};


// =========================
// FUNCIONES AUXILIARES
// =========================

Usuario* buscarUsuario(vector<Usuario>& usuarios, int idUsuario) {
    for (int i = 0; i < (int)usuarios.size(); i++) {
        if (usuarios[i].id == idUsuario) {
            return &usuarios[i];
        }
    }
    return NULL;
}

Producto* buscarProducto(vector<Producto>& productos, int idProducto) {
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].id == idProducto) {
            return &productos[i];
        }
    }
    return NULL;
}

Carrito* buscarCarrito(vector<Carrito>& carritos, int idCarrito) {
    for (int i = 0; i < (int)carritos.size(); i++) {
        if (carritos[i].idCarrito == idCarrito) {
            return &carritos[i];
        }
    }
    return NULL;
}

double calcularSubtotalCarrito(Carrito carrito) {
    double subtotal = 0;

    for (int i = 0; i < (int)carrito.items.size(); i++) {
        subtotal += carrito.items[i].producto.precio * carrito.items[i].cantidad;
    }

    return subtotal;
}

void mostrarLinea() {
    cout << "----------------------------------------------" << endl;
}


// =========================
// PUNTO 1 - PEDRO LEON
// Listar productos del carrito por usuario
// Un usuario no puede tener mas de 2 carritos activos
// =========================

int contarCarritosActivosUsuario(vector<Carrito> carritos, int idUsuario) {
    int contador = 0;

    for (int i = 0; i < (int)carritos.size(); i++) {
        if (carritos[i].idUsuario == idUsuario && carritos[i].pagado == false) {
            contador++;
        }
    }

    return contador;
}

void crearCarrito(vector<Carrito>& carritos, vector<Usuario>& usuarios, int& siguienteCarrito, int idUsuario) {
    Usuario* usuario = buscarUsuario(usuarios, idUsuario);

    if (usuario == NULL) {
        throw runtime_error("No existe el usuario.");
    }

    int carritosActivos = contarCarritosActivosUsuario(carritos, idUsuario);

    if (carritosActivos >= 2) {
        throw runtime_error("El usuario no puede tener mas de 2 carritos activos.");
    }

    Carrito nuevoCarrito;
    nuevoCarrito.idCarrito = siguienteCarrito;
    nuevoCarrito.idUsuario = idUsuario;
    nuevoCarrito.pagado = false;

    carritos.push_back(nuevoCarrito);
    siguienteCarrito++;

    cout << "Carrito creado correctamente para el usuario " << usuario->nombre << endl;
}

void agregarProductoAlCarrito(vector<Carrito>& carritos, vector<Producto>& productos, int idCarrito, int idProducto, int cantidad) {
    if (cantidad <= 0) {
        throw runtime_error("La cantidad debe ser mayor que cero.");
    }

    Carrito* carrito = buscarCarrito(carritos, idCarrito);
    Producto* producto = buscarProducto(productos, idProducto);

    if (carrito == NULL) {
        throw runtime_error("No existe el carrito.");
    }

    if (producto == NULL) {
        throw runtime_error("No existe el producto.");
    }

    if (carrito->pagado == true) {
        throw runtime_error("No se puede modificar un carrito ya pagado.");
    }

    for (int i = 0; i < (int)carrito->items.size(); i++) {
        if (carrito->items[i].producto.id == idProducto) {
            carrito->items[i].cantidad += cantidad;
            return;
        }
    }

    ItemCarrito item;
    item.producto = *producto;
    item.cantidad = cantidad;

    carrito->items.push_back(item);
}

void listarProductosCarritoPorUsuario(vector<Carrito> carritos, vector<Usuario> usuarios, int idUsuario) {
    Usuario usuarioEncontrado;
    bool existeUsuario = false;

    for (int i = 0; i < (int)usuarios.size(); i++) {
        if (usuarios[i].id == idUsuario) {
            usuarioEncontrado = usuarios[i];
            existeUsuario = true;
        }
    }

    if (!existeUsuario) {
        cout << "No existe el usuario." << endl;
        return;
    }

    cout << endl;
    cout << "PRODUCTOS DEL CARRITO POR USUARIO" << endl;
    mostrarLinea();
    cout << "Usuario: " << usuarioEncontrado.id << " - " << usuarioEncontrado.nombre << endl;

    bool tieneCarritos = false;

    for (int i = 0; i < (int)carritos.size(); i++) {
        if (carritos[i].idUsuario == idUsuario) {
            tieneCarritos = true;

            cout << endl;
            cout << "Carrito #" << carritos[i].idCarrito << endl;
            cout << "Estado: " << (carritos[i].pagado ? "Pagado" : "Pendiente") << endl;

            if (carritos[i].items.size() == 0) {
                cout << "El carrito esta vacio." << endl;
            }

            for (int j = 0; j < (int)carritos[i].items.size(); j++) {
                cout << "ID producto: " << carritos[i].items[j].producto.id << endl;
                cout << "Nombre: " << carritos[i].items[j].producto.nombre << endl;
                cout << "Cantidad: " << carritos[i].items[j].cantidad << endl;
                cout << "Precio unitario: $" << carritos[i].items[j].producto.precio << endl;
                cout << "Total producto: $" << carritos[i].items[j].producto.precio * carritos[i].items[j].cantidad << endl;
                mostrarLinea();
            }
        }
    }

    if (!tieneCarritos) {
        cout << "El usuario no tiene carritos registrados." << endl;
    }
}


// =========================
// PUNTO 2 - LUIS EL PECHICHON
// Generar orden de compra en archivo .txt
// =========================

OrdenDeCompra crearOrdenDeCompra(int& siguienteOrden, Usuario usuario, Carrito carrito, double envio) {
    OrdenDeCompra orden;

    orden.idOrden = siguienteOrden;
    orden.usuario = usuario;
    orden.productos = carrito.items;
    orden.subtotal = calcularSubtotalCarrito(carrito);
    orden.impuestos = orden.subtotal * 0.19;
    orden.envio = envio;

    if (usuario.tieneBono == true) {
        orden.descuento = orden.subtotal * 0.50;
    } else {
        orden.descuento = 0;
    }

    orden.total = orden.subtotal + orden.impuestos + orden.envio - orden.descuento;

    siguienteOrden++;

    return orden;
}

void guardarOrdenEnTxt(OrdenDeCompra orden) {
    char nombreArchivo[80];
    sprintf(nombreArchivo, "orden_%d.txt", orden.idOrden);

    ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo crear el archivo de la orden.");
    }

    archivo << fixed << setprecision(2);

    archivo << "ORDEN DE COMPRA" << endl;
    archivo << "IdOrden: " << orden.idOrden << endl;
    archivo << "Usuario: " << orden.usuario.id << " - " << orden.usuario.nombre << endl;
    archivo << endl;

    archivo << "PRODUCTOS COMPRADOS" << endl;

    for (int i = 0; i < (int)orden.productos.size(); i++) {
        archivo << "Producto ID: " << orden.productos[i].producto.id << endl;
        archivo << "Nombre: " << orden.productos[i].producto.nombre << endl;
        archivo << "Cantidad: " << orden.productos[i].cantidad << endl;
        archivo << "Precio unitario: $" << orden.productos[i].producto.precio << endl;
        archivo << "Total producto: $" << orden.productos[i].producto.precio * orden.productos[i].cantidad << endl;
        archivo << "----------------------------------------------" << endl;
    }

    archivo << endl;
    archivo << "Subtotal: $" << orden.subtotal << endl;
    archivo << "Impuestos: $" << orden.impuestos << endl;
    archivo << "Envio: $" << orden.envio << endl;
    archivo << "Descuento bono 50%: $" << orden.descuento << endl;
    archivo << "Total: $" << orden.total << endl;

    archivo.close();

    cout << "Archivo generado: " << nombreArchivo << endl;
}

void guardarCarritoEnTxt(Carrito carrito, Usuario usuario) {
    char nombreArchivo[120];
    sprintf(nombreArchivo, "carrito_usuario_%d_carrito_%d.txt", usuario.id, carrito.idCarrito);

    ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo crear el archivo del carrito.");
    }

    archivo << fixed << setprecision(2);

    archivo << "CARRITO DE COMPRA" << endl;
    archivo << "Id carrito: " << carrito.idCarrito << endl;
    archivo << "Usuario: " << usuario.id << " - " << usuario.nombre << endl;
    archivo << "Estado: " << (carrito.pagado ? "Pagado" : "Pendiente") << endl;
    archivo << "Bono disponible 50%: " << (usuario.tieneBono ? "SI" : "NO") << endl;
    archivo << endl;

    archivo << "PRODUCTOS" << endl;

    for (int i = 0; i < (int)carrito.items.size(); i++) {
        archivo << "Producto ID: " << carrito.items[i].producto.id << endl;
        archivo << "Nombre: " << carrito.items[i].producto.nombre << endl;
        archivo << "Cantidad: " << carrito.items[i].cantidad << endl;
        archivo << "Precio unitario: $" << carrito.items[i].producto.precio << endl;
        archivo << "Total producto: $" << carrito.items[i].producto.precio * carrito.items[i].cantidad << endl;
        archivo << "----------------------------------------------" << endl;
    }

    archivo << "Subtotal carrito: $" << calcularSubtotalCarrito(carrito) << endl;

    if (usuario.tieneBono == true) {
        archivo << "Este usuario tiene bono del 50% para aplicar en esta compra." << endl;
    }

    archivo.close();

    cout << "Archivo generado: " << nombreArchivo << endl;
}

void pagarCarrito(vector<Carrito>& carritos, vector<Usuario>& usuarios, vector<OrdenDeCompra>& ordenes, int& siguienteOrden, int idCarrito) {
    Carrito* carrito = buscarCarrito(carritos, idCarrito);

    if (carrito == NULL) {
        throw runtime_error("No existe el carrito.");
    }

    if (carrito->pagado == true) {
        throw runtime_error("El carrito ya fue pagado.");
    }

    if (carrito->items.size() == 0) {
        throw runtime_error("No se puede pagar un carrito vacio.");
    }

    Usuario* usuario = buscarUsuario(usuarios, carrito->idUsuario);

    if (usuario == NULL) {
        throw runtime_error("No existe el usuario del carrito.");
    }

    OrdenDeCompra orden = crearOrdenDeCompra(siguienteOrden, *usuario, *carrito, 12000);

    carrito->pagado = true;

    if (usuario->tieneBono == true) {
        usuario->tieneBono = false;
    }

    ordenes.push_back(orden);
    guardarOrdenEnTxt(orden);

    cout << "Orden generada correctamente. Total pagado: $" << fixed << setprecision(2) << orden.total << endl;
}


// =========================
// PUNTO 3 - ALEJANDRO RADA
// Listar productos mas vendidos
// =========================

void agregarVentaProducto(map<int, VentaProducto>& ventas, ItemCarrito item, int idOrden) {
    int idProducto = item.producto.id;

    if (ventas.find(idProducto) == ventas.end()) {
        VentaProducto venta;
        venta.idProducto = item.producto.id;
        venta.nombreProducto = item.producto.nombre;
        venta.cantidadVendida = 0;
        ventas[idProducto] = venta;
    }

    ventas[idProducto].cantidadVendida += item.cantidad;
    ventas[idProducto].ordenes.push_back(idOrden);
}

bool compararVentas(VentaProducto a, VentaProducto b) {
    return a.cantidadVendida > b.cantidadVendida;
}

void listarProductosMasVendidos(vector<OrdenDeCompra> ordenes) {
    map<int, VentaProducto> ventas;

    for (int i = 0; i < (int)ordenes.size(); i++) {
        for (int j = 0; j < (int)ordenes[i].productos.size(); j++) {
            agregarVentaProducto(ventas, ordenes[i].productos[j], ordenes[i].idOrden);
        }
    }

    vector<VentaProducto> ranking;

    for (map<int, VentaProducto>::iterator it = ventas.begin(); it != ventas.end(); it++) {
        ranking.push_back(it->second);
    }

    sort(ranking.begin(), ranking.end(), compararVentas);

    cout << endl;
    cout << "PRODUCTOS MAS VENDIDOS" << endl;
    mostrarLinea();

    if (ranking.size() == 0) {
        cout << "No hay ventas registradas." << endl;
        return;
    }

    for (int i = 0; i < (int)ranking.size(); i++) {
        cout << "ID producto: " << ranking[i].idProducto << endl;
        cout << "Nombre: " << ranking[i].nombreProducto << endl;
        cout << "Cantidad vendida: " << ranking[i].cantidadVendida << endl;
        cout << "Ordenes donde se vendio: ";

        for (int j = 0; j < (int)ranking[i].ordenes.size(); j++) {
            cout << "#" << ranking[i].ordenes[j] << " ";
        }

        cout << endl;
        mostrarLinea();
    }
}


// =========================
// PUNTO 4 - ALEJANDRO RADA
// Ganancias y bono del 50%
// =========================

void listarGananciasPlataforma(vector<OrdenDeCompra> ordenes) {
    double subtotalGeneral = 0;
    double impuestosGeneral = 0;
    double envioGeneral = 0;
    double descuentosGeneral = 0;
    double totalGeneral = 0;

    for (int i = 0; i < (int)ordenes.size(); i++) {
        subtotalGeneral += ordenes[i].subtotal;
        impuestosGeneral += ordenes[i].impuestos;
        envioGeneral += ordenes[i].envio;
        descuentosGeneral += ordenes[i].descuento;
        totalGeneral += ordenes[i].total;
    }

    cout << endl;
    cout << "GANANCIAS DE LA PLATAFORMA" << endl;
    mostrarLinea();
    cout << fixed << setprecision(2);
    cout << "Subtotal de todas las ordenes: $" << subtotalGeneral << endl;
    cout << "Impuestos de todas las ordenes: $" << impuestosGeneral << endl;
    cout << "Envios cobrados: $" << envioGeneral << endl;
    cout << "Descuentos aplicados: $" << descuentosGeneral << endl;
    cout << "Total de todas las ordenes: $" << totalGeneral << endl;
}

void aplicarBonoSiOrdenSuperaValor(vector<Usuario>& usuarios, OrdenDeCompra orden, double valorMinimo) {
    if (orden.total > valorMinimo) {
        Usuario* usuario = buscarUsuario(usuarios, orden.usuario.id);

        if (usuario != NULL) {
            usuario->tieneBono = true;

            cout << endl;
            cout << "BONO ENTREGADO" << endl;
            mostrarLinea();
            cout << "La orden #" << orden.idOrden << " supero el valor de $" << valorMinimo << endl;
            cout << "Usuario beneficiado: " << usuario->nombre << endl;
            cout << "Bono para proximo carrito: 50%" << endl;
        }
    }
}

void revisarBonosPorOrdenes(vector<Usuario>& usuarios, vector<OrdenDeCompra> ordenes, double valorMinimo) {
    for (int i = 0; i < (int)ordenes.size(); i++) {
        aplicarBonoSiOrdenSuperaValor(usuarios, ordenes[i], valorMinimo);
    }
}


// =========================
// DATOS DE PRUEBA
// =========================

void cargarUsuarios(vector<Usuario>& usuarios) {
    ifstream archivo("Usuarios.txt");

    if (!archivo.is_open()) {
        cout << "No se pudo abrir Usuarios.txt" << endl;
        return;
    }

    string linea;

    getline(archivo, linea); // encabezado

    while (getline(archivo, linea)) {
        stringstream ss(linea);

        Usuario u;
        string temp;

        getline(ss, temp, ',');
        u.id = atoi(temp.c_str());

        getline(ss, u.nombre, ',');

        // Saltar correo
        getline(ss, temp, ',');

        // Saltar contraseña
        getline(ss, temp, ',');

        // Saltar dirección
        getline(ss, temp, ',');

        // Saltar método de pago
        getline(ss, temp);

        u.tieneBono = false;

        usuarios.push_back(u);
    }

    archivo.close();
}
void cargarProductos(vector<Producto>& productos) {
    ifstream archivo("Productos.txt");

    if (!archivo.is_open()) {
        cout << "No se pudo abrir Productos.txt" << endl;
        return;
    }

    string linea;

    getline(archivo, linea); // encabezado

    while (getline(archivo, linea)) {
        stringstream ss(linea);

        Producto p;
        string temp;

        getline(ss, temp, ',');
        p.id = atoi(temp.c_str());

        getline(ss, p.nombre, ',');

        // Saltar descripción
        getline(ss, temp, ',');

        getline(ss, temp, ',');
        p.precio = atof(temp.c_str());

        productos.push_back(p);
    }

    archivo.close();
}

}

void ejecutarDemostracion() {
    
    cargarDatosIniciales(usuarios, productos);
    crearCarrito(carritos, usuarios, siguienteCarrito, 1);
    crearCarrito(carritos, usuarios, siguienteCarrito, 2);
    crearCarrito(carritos, usuarios, siguienteCarrito, 3);

    agregarProductoAlCarrito(carritos, productos, 1, 1, 2);
    agregarProductoAlCarrito(carritos, productos, 1, 2, 1);
    agregarProductoAlCarrito(carritos, productos, 1, 3, 1);

    agregarProductoAlCarrito(carritos, productos, 2, 2, 3);
    agregarProductoAlCarrito(carritos, productos, 2, 4, 1);

    agregarProductoAlCarrito(carritos, productos, 3, 1, 1);
    agregarProductoAlCarrito(carritos, productos, 3, 5, 2);
    
    vector<Usuario> usuarios;


    vector<Producto> productos;
    vector<Carrito> carritos;
    vector<OrdenDeCompra> ordenes;

    int siguienteCarrito = 1;
    int siguienteOrden = 1;
   

// =========================
// MAIN
// =========================

int main() {
    try {
        ejecutarDemostracion();
    } catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
