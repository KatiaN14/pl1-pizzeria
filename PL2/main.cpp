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
                idVenta = leerTexto("Id de la venta (ej. V10003): ");
                buscarVenta(centros, idVenta);
                break;

            case 5:   // Extraer una venta
                idVenta = leerTexto("Id de la venta a extraer: ");
                extraerVenta(centros, idVenta);
                break;

            case 6:   // Trasladar una venta a otro centro
                idVenta = leerTexto("Id de la venta a trasladar: ");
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
                cout << "Hasta pronto!" << endl;
                break;

            default:
                cout << "Opcion no valida, introduzca un numero de 0 a 8." << endl;
        }
        cout << endl;

    } while (opcion != 0);

    //al elegir 0 se sale del bucle, termina el main y se llaman solos los destructores de centros y nuevas: //NUEVA
    //~Arbol -> Podar -> delete de cada NodoC -> ~NodoC -> delete lista -> ~Lista (borra cada NodoV con su venta) //NUEVA
    return 0;
}
