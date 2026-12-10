/*
 * ============================================================================
 *  main.cpp
 *  PL2 Estructuras de Datos - Centro de control de la cadena Pizza Napoli
 *
 *  Flujo del programa:
 *    1) Se crean N_CENTROS centros (ids unicos, localidades distintas,
 *       listas vacias) y se insertan en el ABB.
 *    2) Se muestra el arbol inicial.
 *    3) Se generan N_VENTAS ventas y se muestran.
 *    4) Tras pulsar Enter se reparten entre los centros y se muestra el arbol.
 *    5) Menu de opciones hasta que el usuario elige 0.
 *
 *  Aqui solo hay lectura de datos y llamadas: todas las funciones
 *  estan en napoli.cpp.
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#include "napoli.h"

using namespace std;

int main()
{
    srand(time(NULL));   // semilla distinta en cada ejecucion

    Arbol centros;              // ABB con todos los centros
    Lista nuevas;               // lote de ventas recien generado (antes de repartir)
    int   contadorVentas = 0;   // para que cada id_venta sea unico

    int    opcion;
    int    id;
    int    idDestino;
    string localidad;
    string idVenta;

    /* ------------------------- ARRANQUE ------------------------- */
    generarCentros(centros);
    cout << "Creando el ABB con " << N_CENTROS << " centros:" << endl;
    mostrarResumenArbol(centros, "Arbol inicial:");

    generarYDistribuir(centros, nuevas, contadorVentas);

    /* --------------------------- MENU --------------------------- */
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
            case 1:   // Insertar un centro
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

            case 2:   // Borrar un centro (y todas sus ventas)
                id = leerEntero("Id del centro a borrar: ");
                if (centros.Borrar(id))
                    cout << "Centro " << id << " y todas sus ventas eliminados." << endl;
                else
                    cout << "No existe ningun centro con id " << id << endl;
                break;

            case 3:   // Mostrar las ventas de un centro
                id = leerEntero("Id del centro: ");
                mostrarVentasCentro(centros, id);
                break;

            case 4:   // Buscar una venta
                idVenta = aMayusculas(leerTexto("Id de la venta (ej. V10003): "));
                buscarVenta(centros, idVenta);
                break;

            case 5:   // Extraer una venta
                idVenta = aMayusculas(leerTexto("Id de la venta a extraer: "));
                extraerVenta(centros, idVenta);
                break;

            case 6:   // Trasladar una venta a otro centro
                idVenta   = aMayusculas(leerTexto("Id de la venta a trasladar: "));
                idDestino = leerEntero("Id del centro destino: ");
                trasladarVenta(centros, idVenta, idDestino);
                break;

            case 7:   // Estadisticas
                centros.mostrarEstadisticas();
                break;

            case 8:   // Nuevo lote de ventas
                generarYDistribuir(centros, nuevas, contadorVentas);
                break;

            case 0:   // Salir
                cout << "Liberando memoria y saliendo. Hasta pronto!" << endl;
                break;

            default:
                cout << "Opcion no valida, introduzca un numero de 0 a 8." << endl;
        }
        cout << endl;

    } while (opcion != 0);

    // Al terminar main se ejecutan los destructores automaticamente:
    //   ~Arbol -> Podar -> delete de cada NodoC -> ~NodoC -> delete lista -> ~Lista
    // asi se libera toda la memoria dinamica.
    return 0;
}
