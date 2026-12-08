#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <cstdio>
using namespace std;
const char* ARCHIVO = "inventario.txt";
const char* ARCHIVO_TEMP = "temp.txt";
const string MARCA_CODIGO = " |Codigo ";
struct Producto { //estructura con los datos de los diferentes porducots
    string nombre;
    int precio;
    int cantidad;
    int codigo;
};
int leerEntero(const string& mensaje) {// Lee un entero validando que el usuario realmente escriba un numero.
    int valor;
    string basura;
    cout << mensaje;
    while (!(cin >> valor)) {
        cin.clear();
        getline(cin, basura);// Usa getline() para limpiar el resto de la linea sin necesitar <limits>.
        cout << "Entrada invalida, ingrese un numero: ";
    }
    getline(cin, basura);
    return valor;
}
int extraerCodigo(const string& linea) {
    size_t pos = linea.rfind(MARCA_CODIGO);
    if (pos == string::npos) {
        return 0;// Devuelve 0 si la linea no tiene un codigo valido.
    }
    int codigo = atoi(linea.substr(pos + MARCA_CODIGO.size()).c_str());
    if (codigo > 0) {
        return codigo;
    }
    return 0;
}
bool codigoExiste(int codigo) {// Recorre el archivo y dice si el codigo ya esta registrado.
    ifstream archivo(ARCHIVO);
    if (!archivo.is_open()) {
        return false;
    }
    string linea;
    while (getline(archivo, linea)) {
        if (extraerCodigo(linea) == codigo) {
            return true;
        }
    }
    return false;
}
void registrarProducto() {
    Producto p;
    cout << "REGISTRO PARA PRODUCTOS\n";
    while (true) {
        p.codigo = leerEntero("Ingrese el codigo del producto (0 para cancelar)\n");
        if (p.codigo == 0) {
            cout << "Registro cancelado.\n";
            return;
        }
        if (p.codigo < 0) {
            cout << "El codigo debe ser un numero positivo.\n";
        } else if (codigoExiste(p.codigo)) {
            cout << "ERROR, ese codigo ya esta registrado. Pruebe con otro.\n";
        } else {
            break;
        }
    }
    cout << "Ingrese el nombre del producto\n";
    getline(cin, p.nombre);
    p.precio = leerEntero("Ingrese el precio por unidad\n");
    p.cantidad = leerEntero("Ingrese la cantidad disponible\n");
    ofstream archivo(ARCHIVO, ios::app);
    if (!archivo.is_open()) {
        cout << "ERROR, es imposible abrir el archivo 'inventario' para escritura\n";
        return;
    }
    archivo << p.nombre << " |Precio Unidad " << p.precio
            << " |Cantidad Disponible " << p.cantidad
            << MARCA_CODIGO << p.codigo << endl;
    archivo.close();
    cout << "Producto registrado.\n";
}
void registrosInventario() {
    ifstream archivo(ARCHIVO);
    if (!archivo.is_open()) {
        cout << "ERROR, puede que no hayan registros de productos...\n";
        return;
    }
    cout << "INVENTARIO ACTUAL\n";
    string linea;
    bool hayRegistros = false;
    while (getline(archivo, linea)) {
        if (!linea.empty()) {
            cout << "-" << linea << endl;
            hayRegistros = true;
        }
    }
    if (!hayRegistros) {
        cout << "No hay registros de productos...\n";
    }
    archivo.close();
}
void eliminarProducto() {
    ifstream entrada(ARCHIVO);// aca se verifica que el archivo existe y el mismo tenga registros
    if (!entrada.is_open()) {
        cout << "ERROR, puede que no hayan registros de productos...\n";
        return;
    }
    string linea;
    bool hayRegistros = false;
    while (getline(entrada, linea)) {
        if (!linea.empty()) {
            hayRegistros = true;
            break;
        }
    }
    entrada.close();
    if (!hayRegistros) {
        cout << "No hay productos para eliminar.\n";
        return;
    }
    int codigo = leerEntero("Ingrese el codigo del producto a eliminar\n");//se pide el codigo para eliminar el producto correspondinte
    if (codigo <= 0) {
        cout << "Codigo invalido.\n";
        return;
    }
    entrada.open(ARCHIVO);
    string lineaEncontrada = "";
    while (getline(entrada, linea)) {
        if (!linea.empty() && extraerCodigo(linea) == codigo) {
            lineaEncontrada = linea;
            break;
        }
    }
    entrada.close();
    if (lineaEncontrada.empty()) {
        cout << "No existe ningun producto con ese codigo.\n";//Devuelve este mensaje si el codigo ingresado no coincide en el registro
        return;
    }
    cout << "Se va a eliminar: " << lineaEncontrada << endl; //Medida de seguridad en caso de que se seleccione la opcion por error
    cout << "Confirmar? (s/n)\n";
    char respuesta;
    string basura;
    cin >> respuesta;
    getline(cin, basura);
    if (respuesta != 's' && respuesta != 'S') {
        cout << "Eliminacion cancelada.\n";
        return;
    }
    entrada.open(ARCHIVO);//se copian todas los registros salvo el que se desea eliminar 
    ofstream salida(ARCHIVO_TEMP);
    if (!entrada.is_open() || !salida.is_open()) {
        cout << "ERROR al procesar los archivos.\n";
        return;
    }
    while (getline(entrada, linea)) {
        if (!linea.empty() && extraerCodigo(linea) != codigo) {
            salida << linea << endl;
        }
    }
    entrada.close();
    salida.close();
    remove(ARCHIVO);//se reeemplaza el archivo temporal por el persistente ('temp' pasa a llamarse S'inventario')
    rename(ARCHIVO_TEMP, ARCHIVO);
    cout << "Producto eliminado.\n";
}
int main() {
    int opcion;
    do { //mientras que la opcion NO sea 4 se mostrara el siguiente menu
        cout << "\nSISTEMA DE INVENTARIO\n";
        cout << "1- Registrar producto\n";
        cout << "2- Ver tabla de productos\n";
        cout << "3- Eliminar producto\n";
        cout << "4- Salir del sistema\n";
        opcion = leerEntero("SELECCIONE UNA OPCION\n");
        switch (opcion) {
            case 1:
                registrarProducto();
                break;
            case 2:
                registrosInventario();
                break;
            case 3:
                eliminarProducto();
                break;
            case 4:
                cout << "Saliendo del programa\n";
                break;
            default:
                cout << "ERROR, opcion invalida...\n";
            break;
        }
    } while (opcion != 4);//condicional para cerrar el menu
    system("PAUSE");
    return 0;
    //ole ole samba!
}
