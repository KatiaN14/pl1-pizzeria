/*
1) al comenzar el programa se crean N_CENTROS y se insertan en el árbol, tiene ids únicos y listas vacías y localidades diferentes
2) se generan N_VENTAS aleatorias
3) se muestra resumen inicial de árbol creado
4) se distribuyen las ventas a los centros y se muestra un menu de opciones

Menú
1) Insertar un centro
    - se inserta de fomra manual el id y la localidad (se comprueba que id no existe, se añade al árbol con lista de ventas vacía)
    - se informa si id ya existe
2) Borrar un centro 
    - se indica el id del centro que se quiere eliminar, si existe se elimina del arbol, junto con todas las ventas, liberando la memoria dinamica 
    - se informa si no existe
3) Mostrar las ventas de un centro 
    - se introduce id del centro y se muestra su localidad y todas las ventas en su orden de incorporación
    - si no hay ventas, se indica expresamente
    CENTRO 381 - MÓSTOLES
    Venta   Pizza   Categoría    Unidades    Fecha
    ---------------------------------------------
    V21508  NP01    Tradicional         3    12-10-2026
4) Buscar una venta
    - se indica id de venta, si se encuentra se muestran sus datos y el centro perteneciente
    - si no existe, se informa
5) Extraer una venta
    - se indica id de venta, se elimina de la lista del centro 
    - si la venta no existe, no se modifica ?se informa tambien, no?
6) Trasladar una venta a otro centro 
    - se indica id de venta y el id del centro de destino, si ambos existen, la venta pasa al final de la lista de destino, se actualiza su campo id_centro
    - si alguno no existe u origen==destino, se informa de ello 
7) Mostrar estadísticas de los centros 
    - número de ventas registradas y número de pizzas vendidas en cada centro
    - pizza más vendida en total, según la suma de sus unidades
    - centro con más pizzas vendidas
    - si no hay ventas, se indican ceros y se informa de que no es posible determinar elementos con más ventas
8) Generar y distribuir nuevas ventas
    - se generan otras N_VENTAS, se muestran antes de distribuirse
0) Salir del programa
    - se eliminan todas las estructuras de datos utilizadas, liberando la memoria correspondiente
*/

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "napoli.h"

using namespace std;

int main()
{
    srand(time(NULL));   

    Arbol centros;              
    Lista nuevas;               
    int contadorVentas = 0;   //para que id_venta sean únicos, no usar para estadísticas

    int opcion;
    int id;
    int idDestino;
    string localidad;
    string idVenta;

    generarCentros(centros);
    cout << "Creando el ABB con " << N_CENTROS << " centros:" << endl;
    mostrarResumenArbol(centros, "Arbol inicial:");

    generarYDistribuir(centros, nuevas, contadorVentas);

    do {
        cout << "Opciones disponibles:" << endl;
        cout << "1- Insertar un centro." << endl;
        cout << "2- Borrar un centro." << endl;
        cout << "3- Mostrar las ventas de un centro." << endl;
        cout << "4- Buscar una venta." << endl;
        cout << "5- Extraer una venta." << endl;
        cout << "6- Trasladar una venta a otro centro." << endl;
        cout << "7- Mostrar estadisticas de los centros." << endl;
        cout << "8- Generar y distribuir nuevas ventas." << endl;
        cout << "0- Salir del programa." << endl << endl;

        opcion = leerEntero("Seleccione una opcion del menu: ");
        cout << endl;

        switch (opcion) {
            case 1:   
                // Insertar un centro
                id = leerEntero("Id del nuevo centro (100-999): ");
                if (id < 100 || id > 999) {
                    cout << "El id debe tener tres cifras." << endl;
                    break;
                }
                localidad = leerTexto("Localidad: ");
                if (centros.Insertar(id, localidad))
                    cout << "Centro " << id << " insertado." << endl;
                else
                    cout << "Error: ya existe un centro con id " << id << ". No se modifica el arbol." << endl;
                break;

            case 2:   
                // Borrar un centro (y todas sus ventas)
                id = leerEntero("Id del centro a borrar: ");
                if (centros.Borrar(id))
                    cout << "Centro " << id << " y todas sus ventas eliminados." << endl;
                else
                    cout << "No existe ningun centro con id " << id << endl;
                break;

            case 3:   
                // Mostrar las ventas de un centro
                id = leerEntero("Id del centro: ");
                mostrarVentasCentro(centros, id);
                break;

            case 4:   
                // Buscar una venta
                idVenta = leerTexto("Id de la venta (ej. V10003): ");
                buscarVenta(centros, idVenta);
                break;

            case 5:   
                // Extraer una venta
                idVenta = leerTexto("Id de la venta a extraer: ");
                extraerVenta(centros, idVenta);
                break;

            case 6:   
                // Trasladar una venta a otro centro
                idVenta = leerTexto("Id de la venta a trasladar: ");
                idDestino = leerEntero("Id del centro destino: ");
                trasladarVenta(centros, idVenta, idDestino);
                break;

            case 7:   
                // Estadisticas
                centros.mostrarEstadisticas();
                break;

            case 8: 
                // Nuevo lote de ventas
                generarYDistribuir(centros, nuevas, contadorVentas);
                break;

            case 0:   
                // Salir
                cout << "Hasta pronto!" << endl;
                break;

            default:
                cout << "Opcion no valida, introduzca un numero de 0 a 8." << endl;
        }
        cout << endl;

    } while (opcion != 0);

    return 0;
}
