#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

#include "napoli.h"

using namespace std;

//destructor: recorre la lista desde la cabeza liberando cada nodo
Lista::~Lista() {
    pVenta aux;
    esCabeza();
    while (cabeza) {
        aux = cabeza;              // guardo el nodo que voy a borrar
        cabeza = cabeza->siguiente; // avanzo antes de borrarlo
        delete aux;
    }
    cabeza = NULL;
    actual = NULL;
    final  = NULL;
}

// Inserta una venta por el final ('f') o por el principio ('p')
void Lista::insertarNodo(Venta v, char c) {
    pVenta aux;

    if (listaVacia()) {                 
        aux = new NodoV(v, NULL, NULL);
        final=cabeza=aux;
    }
    else if (c == 'f') {                
        aux = new NodoV(v, NULL, NULL);
        aux->anterior = final;          
        final->siguiente = aux;         
        final = aux;                    
    }
    else if (c == 'p') {                
        aux = new NodoV(v, NULL, NULL);
        aux->siguiente = cabeza;
        cabeza->anterior = aux;
        cabeza = aux;
    }
}

void Lista::borrarNodo(char c) {
    pVenta aux = NULL;

    if (listaVacia()) return;           

    if (cabeza == final) {              
        aux = cabeza;
        cabeza = final = NULL;
        delete aux;
    }
    else if (c == 'f') {                
        aux = final;
        final = final->anterior;
        aux->anterior = NULL;
        final->siguiente = NULL;
        delete aux;
    }
    else if (c == 'p') {                
        aux = cabeza;
        cabeza = cabeza->siguiente;
        aux->siguiente = NULL;
        cabeza->anterior = NULL;
        delete aux;
    }
}

void Lista::borrarActual() {
    if (!esActual()) return;

    if (actual == cabeza) {
        borrarNodo('p');
    }
    else if (actual == final) {
        borrarNodo('f');
    }
    else {                                          
        pVenta aux = actual;
        aux->anterior->siguiente = aux->siguiente;  
        aux->siguiente->anterior = aux->anterior;   
        delete aux;
    }
    actual = NULL;                                  
}

bool Lista::listaVacia() {
    return cabeza == NULL;   
}

void Lista::esCabeza() {
    actual = cabeza;
}

void Lista::esFinal() {
    actual = final;
}

void Lista::esSiguiente() {
    if (actual) actual = actual->siguiente;
}

void Lista::esAnterior() {
    if (actual) actual = actual->anterior;
}

bool Lista::esActual() {
    return actual != NULL;
}

Venta Lista::valorActual() {
    if (!esActual()) {
        throw runtime_error("Lista vacia, no se puede encontrar el nodo actual");
    }
    return actual->venta;
}

int Lista::contarVentas() {
    int n = 0;
    esCabeza();
    while (esActual()) {
        n++;
        esSiguiente();
    }
    return n;
}

int Lista::contarUnidades() {
    int total = 0;
    esCabeza();
    while (esActual()) {
        total += actual->venta.unidades;
        esSiguiente();
    }
    return total;
}

bool Lista::buscarVenta(string idVenta, Venta &v) {
    esCabeza();
    while (esActual() && actual->venta.id_venta != idVenta) {
        esSiguiente();
    }
    if (!esActual()) return false;  //no se encontró la venta
    v = actual->venta;
    return true;
}

bool Lista::extraerVenta(string idVenta, Venta &v) {
    if (!buscarVenta(idVenta, v)) return false; 
    borrarActual();
    return true;
}

//unidadesPizza[0] = unidades de NP01, unidadesPizza[1] = NP02, ...
void Lista::sumarUnidadesPorPizza(int unidadesPizza[]) {
    esCabeza();
    while (esActual()) {
        int i = indicePizza(actual->venta.cod_pizza);
        if (i != -1) unidadesPizza[i] += actual->venta.unidades;
        esSiguiente();
    }
}


Arbol::~Arbol() {
    Podar(raiz);
}

bool Arbol::Vacio(pCentro r) {
    return r == NULL;
}

bool Arbol::EsHoja(pCentro r) {
    return !r->derecho && !r->izquierdo;
}

void Arbol::Podar(pCentro &nodo) {
    if (nodo) {
        Podar(nodo->izquierdo);
        Podar(nodo->derecho);
        delete nodo;
        nodo = NULL;
    }
}

//SEGUIIIIR
bool Arbol::Insertar(int id, string localidad) {
    pCentro padre = NULL;

    actual = raiz;
    while (!Vacio(actual) && id != actual->centro.id_centro) {
        padre = actual;
        if (id > actual->centro.id_centro) actual = actual->derecho;
        else                               actual = actual->izquierdo;
    }

    // Si actual no es NULL es que el id ya estaba: no se inserta
    if (!Vacio(actual)) return false;

    // Creamos el centro SOLO cuando sabemos que se va a insertar
    // (asi nunca se crea una lista que luego se pierda)
    Centro c;
    c.id_centro    = id;
    c.localidad    = localidad;
    c.lista_ventas = new Lista();

    if (Vacio(padre))                      raiz = new NodoC(c);            // arbol vacio
    else if (id < padre->centro.id_centro) padre->izquierdo = new NodoC(c);
    else                                   padre->derecho   = new NodoC(c);

    return true;
}

// Borra un centro (y con el, todas sus ventas). Misma logica que el profesor:
// si el nodo no es hoja, se intercambia con el mas izquierdo de la rama derecha
// (o el mas derecho de la izquierda) y se sigue hasta que lo que se borra es una hoja.
bool Arbol::Borrar(int id) {
    pCentro padre = NULL;
    pCentro nodo;
    Centro  aux;

    actual = raiz;
    while (!Vacio(actual)) {
        if (id == actual->centro.id_centro) {           // encontrado
            if (EsHoja(actual)) {                       // es hoja: se borra directamente
                if (padre) {
                    if (padre->derecho == actual)        padre->derecho = NULL;
                    else if (padre->izquierdo == actual) padre->izquierdo = NULL;
                }
                else raiz = NULL;                       // era la raiz y unico nodo

                delete actual;                          // ~NodoC libera su lista
                actual = NULL;
                return true;
            }
            else {                                      // no es hoja
                padre = actual;
                if (actual->derecho) {                  // mas izquierdo de la rama derecha
                    nodo = actual->derecho;
                    while (nodo->izquierdo) {
                        padre = nodo;
                        nodo = nodo->izquierdo;
                    }
                }
                else {                                  // mas derecho de la rama izquierda
                    nodo = actual->izquierdo;
                    while (nodo->derecho) {
                        padre = nodo;
                        nodo = nodo->derecho;
                    }
                }
                // Intercambiamos los centros completos (id, localidad y puntero a lista).
                // El centro a borrar baja a "nodo" y seguimos el bucle desde alli.
                aux           = actual->centro;
                actual->centro = nodo->centro;
                nodo->centro  = aux;
                actual = nodo;
            }
        }
        else {                                          // seguir buscando
            padre = actual;
            if (id > actual->centro.id_centro) actual = actual->derecho;
            else                               actual = actual->izquierdo;
        }
    }
    return false;                                       // no estaba en el arbol
}

// Devuelve true si existe un centro con ese id
bool Arbol::Buscar(int id) {
    actual = raiz;
    while (!Vacio(actual)) {
        if (id == actual->centro.id_centro)     return true;
        else if (id > actual->centro.id_centro) actual = actual->derecho;
        else                                    actual = actual->izquierdo;
    }
    return false;
}

// Igual que Buscar, pero devuelve un puntero al centro para poder usarlo
// (ver su localidad, meter ventas en su lista...). NULL si no existe.
Centro *Arbol::buscarCentro(int id) {
    if (Buscar(id)) return &(actual->centro);   // Buscar deja "actual" en el nodo
    return NULL;
}

// Cuenta los nodos del arbol
int Arbol::NumeroNodos() {
    contador = 0;
    if (!Vacio(raiz)) auxContador(raiz);   // CAMBIO: el original fallaba con el arbol vacio
    return contador;
}

// Recorrido en preorden sumando 1 por cada nodo
void Arbol::auxContador(pCentro nodo) {
    contador++;
    if (nodo->izquierdo) auxContador(nodo->izquierdo);
    if (nodo->derecho)   auxContador(nodo->derecho);
}

// Recorrido inorden (izquierda - nodo - derecha) aplicando "func" a cada centro.
// Al ser un ABB, inorden visita los centros ordenados de menor a mayor id.
void Arbol::InOrden(void (*func)(Centro &), pCentro nodo, bool r) {
    if (raiz == NULL) { cout << "Arbol vacio" << endl; return; }
    if (r) nodo = raiz;
    if (nodo->izquierdo) InOrden(func, nodo->izquierdo, false);
    func(nodo->centro);
    if (nodo->derecho)   InOrden(func, nodo->derecho, false);
}

// Devuelve el nodo que ocupa la posicion k en inorden (k = 0 es el de menor id).
// k se pasa por referencia y va bajando cada vez que se "visita" un nodo.
pCentro Arbol::auxPosicion(pCentro nodo, int &k) {
    if (nodo == NULL) return NULL;

    pCentro encontrado = auxPosicion(nodo->izquierdo, k);   // primero la izquierda
    if (encontrado != NULL) return encontrado;

    if (k == 0) return nodo;                                // este es el k-esimo
    k--;

    return auxPosicion(nodo->derecho, k);                   // luego la derecha
}

// Elige al azar uno de los centros que EXISTEN ahora mismo en el arbol.
// Asi nunca se genera una venta con un id_centro inexistente.
int Arbol::idCentroAleatorio() {
    int n = NumeroNodos();
    if (n == 0) return -1;                        // no hay centros

    int k = calcularSecuenciaAleatoria(n);        // posicion entre 0 y n-1
    return auxPosicion(raiz, k)->centro.id_centro;
}

// Recorre el arbol buscando que centro tiene en su lista la venta idVenta
pCentro Arbol::auxCentroDeVenta(pCentro nodo, string idVenta) {
    if (nodo == NULL) return NULL;

    Venta v;
    if (nodo->centro.lista_ventas->buscarVenta(idVenta, v)) return nodo;

    pCentro encontrado = auxCentroDeVenta(nodo->izquierdo, idVenta);
    if (encontrado == NULL) encontrado = auxCentroDeVenta(nodo->derecho, idVenta);
    return encontrado;
}

// Devuelve el centro que contiene la venta (o NULL si ninguno la tiene)
Centro *Arbol::centroDeVenta(string idVenta) {
    pCentro nodo = auxCentroDeVenta(raiz, idVenta);
    if (nodo == NULL) return NULL;
    return &(nodo->centro);
}

// Recorrido inorden que, en cada centro:
//   - imprime su linea (ventas y pizzas)
//   - acumula los totales y las unidades de cada pizza
//   - recuerda el centro con mas pizzas
// Todo se calcula con lo que hay AHORA en las listas (sin contadores globales).
void Arbol::auxEstadisticas(pCentro nodo, int unidadesPizza[], int &totalVentas,
                            int &totalPizzas, pCentro &mejorCentro, int &maxPizzas) {
    if (nodo == NULL) return;

    auxEstadisticas(nodo->izquierdo, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);

    Lista *ventas = nodo->centro.lista_ventas;
    int numVentas = ventas->contarVentas();
    int numPizzas = ventas->contarUnidades();

    cout << setw(6) << nodo->centro.id_centro << "  "
         << left  << setw(20) << nodo->centro.localidad
         << right << setw(8)  << numVentas
         << setw(9) << numPizzas << endl;

    totalVentas += numVentas;
    totalPizzas += numPizzas;
    ventas->sumarUnidadesPorPizza(unidadesPizza);

    if (numPizzas > maxPizzas) {          // ">" : en empate se queda el primero (menor id)
        maxPizzas   = numPizzas;
        mejorCentro = nodo;
    }

    auxEstadisticas(nodo->derecho, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);
}

// Opcion 7: muestra las estadisticas de todos los centros
void Arbol::mostrarEstadisticas() {
    int     unidadesPizza[N_PIZZAS] = {0};   // todas las casillas a 0
    int     totalVentas = 0;
    int     totalPizzas = 0;
    int     maxPizzas   = 0;
    pCentro mejorCentro = NULL;

    cout << endl << "ESTADISTICAS DE LOS CENTROS" << endl;
    cout << setw(6) << "ID" << "  " << left << setw(20) << "Localidad"
         << right << setw(8) << "Ventas" << setw(9) << "Pizzas" << endl;
    cout << string(45, '-') << endl;

    if (Vacio(raiz)) cout << "No hay centros en el arbol" << endl;
    else auxEstadisticas(raiz, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);

    cout << string(45, '-') << endl;
    cout << setw(28) << "TOTAL" << setw(8) << totalVentas << setw(9) << totalPizzas << endl << endl;

    // Sin ventas no se puede decir cual es la pizza / el centro que mas vende
    if (totalPizzas == 0) {
        cout << "No hay ventas: no es posible determinar la pizza mas vendida "
             << "ni el centro con mas pizzas vendidas." << endl;
        return;
    }

    // Pizza mas vendida: la casilla con mas unidades
    int mejorPizza = 0;
    for (int i = 1; i < N_PIZZAS; i++) {
        if (unidadesPizza[i] > unidadesPizza[mejorPizza]) mejorPizza = i;
    }

    cout << "Pizza mas vendida: " << CODIGOS_PIZZA[mejorPizza] << " ("
         << NOMBRES_PIZZA[mejorPizza] << ") con " << unidadesPizza[mejorPizza]
         << " unidades" << endl;
    cout << "Centro con mas pizzas vendidas: " << mejorCentro->centro.id_centro
         << " (" << mejorCentro->centro.localidad << ") con " << maxPizzas
         << " pizzas" << endl;
}


/* ############################################################################
 *  3. GENERACION ALEATORIA DE DATOS
 * ######################################################################### */

// Numero aleatorio entre 0 y x-1 (la misma que en la PL1)
int calcularSecuenciaAleatoria(int x) {
    return rand() % x;
}

// id de tres cifras (100-999) que no exista ya en el arbol
int generarIdCentro(Arbol &centros) {
    int id;
    do {
        id = 100 + calcularSecuenciaAleatoria(900);
    } while (centros.Buscar(id));
    return id;
}

// "V" + cinco cifras. El contador NO es global: vive en el main y se pasa
// por referencia, asi cada id es unico durante toda la ejecucion.
string generarIdVenta(int contador) {
    return "V" + to_string(10000 + contador);
}

// Fecha valida de 2026 (2026 no es bisiesto: febrero tiene 28 dias)
Fecha generarFecha() {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    Fecha f;
    f.anio = ANIO_VENTAS;
    f.mes  = 1 + calcularSecuenciaAleatoria(12);               // 1..12
    f.dia  = 1 + calcularSecuenciaAleatoria(diasMes[f.mes - 1]); // 1..dias del mes
    return f;
}

// Genera una venta aleatoria asignada a un centro que existe
Venta generarVenta(Arbol &centros, int &contadorVentas) {
    Venta v;
    int pizza = calcularSecuenciaAleatoria(N_PIZZAS);   // posicion en el catalogo

    v.id_centro   = centros.idCentroAleatorio();
    v.id_venta    = generarIdVenta(contadorVentas);
    contadorVentas++;
    v.cod_pizza   = CODIGOS_PIZZA[pizza];
    v.categoria   = CATEGORIAS_PIZZA[pizza];            // misma posicion -> misma pizza
    v.unidades    = 1 + calcularSecuenciaAleatoria(20); // 1..20
    v.fecha_venta = generarFecha();
    return v;
}

// Crea los N_CENTROS iniciales con localidades distintas.
// Desordenamos una copia de LOCALIDADES (algoritmo de Fisher-Yates) y cogemos
// las primeras: asi no se repite ninguna.
void generarCentros(Arbol &centros) {
    string disponibles[N_LOCALIDADES];
    for (int i = 0; i < N_LOCALIDADES; i++) disponibles[i] = LOCALIDADES[i];

    for (int i = N_LOCALIDADES - 1; i > 0; i--) {
        int j = calcularSecuenciaAleatoria(i + 1);   // posicion entre 0 e i
        string aux     = disponibles[i];             // intercambio i <-> j
        disponibles[i] = disponibles[j];
        disponibles[j] = aux;
    }

    for (int i = 0; i < N_CENTROS && i < N_LOCALIDADES; i++) {
        centros.Insertar(generarIdCentro(centros), disponibles[i]);
    }
}

// Genera N_VENTAS y las mete al final de la lista "nuevas".
// Devuelve false si no hay centros (no se puede asignar ninguna venta).
bool generarVentas(Lista &nuevas, Arbol &centros, int &contadorVentas) {
    if (centros.NumeroNodos() == 0) return false;

    for (int i = 0; i < N_VENTAS; i++) {
        nuevas.insertarNodo(generarVenta(centros, contadorVentas), 'f');
    }
    return true;
}

// Pasa cada venta de "nuevas" al final de la lista de su centro.
// Se saca siempre la primera, asi se respeta el orden y "nuevas" queda vacia
// lista para el siguiente lote.
void distribuirVentas(Lista &nuevas, Arbol &centros) {
    while (!nuevas.listaVacia()) {
        nuevas.esCabeza();
        Venta v = nuevas.valorActual();

        Centro *c = centros.buscarCentro(v.id_centro);
        if (c != NULL) c->lista_ventas->insertarNodo(v, 'f');

        nuevas.borrarNodo('p');
    }
}


/* ############################################################################
 *  4. CONVERSIONES Y PANTALLA
 * ######################################################################### */

// Fecha -> "DD-MM-AAAA" (con cero delante si hace falta)
string fechaATexto(Fecha f) {
    string dia = (f.dia < 10 ? "0" : "") + to_string(f.dia);
    string mes = (f.mes < 10 ? "0" : "") + to_string(f.mes);
    return dia + "-" + mes + "-" + to_string(f.anio);
}

// Pasa un texto a mayusculas letra a letra
string aMayusculas(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = toupper(s[i]);
    }
    return s;
}

// Posicion de una pizza en el catalogo (-1 si el codigo no existe)
int indicePizza(string codigo) {
    for (int i = 0; i < N_PIZZAS; i++) {
        if (CODIGOS_PIZZA[i] == codigo) return i;
    }
    return -1;
}

// Una linea del resumen del arbol. Tiene la forma void(Centro&) para poder
// pasarla a InOrden igual que el profesor pasa Mostrar(int&).
void mostrarResumenCentro(Centro &c) {
    cout << "ID: " << c.id_centro
         << " Localidad: " << setw(20) << c.localidad
         << " Num ventas: " << c.lista_ventas->contarVentas() << endl;
}

void mostrarResumenArbol(Arbol &centros, string titulo) {
    cout << titulo << endl;
    centros.InOrden(mostrarResumenCentro);
    cout << endl;
}

// Tabla de ventas recien generadas (con la columna ID Centro)
void mostrarVentasNuevas(Lista &nuevas) {
    cout << "Ventas nuevas:" << endl;
    cout << "|" << setw(11) << "ID Centro|" << setw(10) << "ID Venta|" << setw(8) << "Pizza|"
         << setw(13) << "Categoria|" << setw(10) << "Unidades|" << setw(12) << "Fecha|" << endl;
    cout << string(65, '-') << endl;

    // Recorremos con el cursor: no hace falta vaciar la lista para mostrarla
    nuevas.esCabeza();
    while (nuevas.esActual()) {
        Venta v = nuevas.valorActual();
        cout << "|" << setw(10) << v.id_centro << "|" << setw(9) << v.id_venta
             << "|" << setw(7)  << v.cod_pizza << "|" << setw(12) << v.categoria
             << "|" << setw(9)  << v.unidades  << "|" << setw(11) << fechaATexto(v.fecha_venta)
             << "|" << endl;
        nuevas.esSiguiente();
    }
}

// Opcion 3: ventas de un centro en el orden en que se incorporaron
void mostrarVentasCentro(Arbol &centros, int id) {
    Centro *c = centros.buscarCentro(id);
    if (c == NULL) {
        cout << "No existe ningun centro con id " << id << endl;
        return;
    }

    cout << endl << "CENTRO " << c->id_centro << " - " << aMayusculas(c->localidad) << endl;

    Lista *ventas = c->lista_ventas;
    if (ventas->listaVacia()) {
        cout << "El centro no tiene ventas registradas." << endl;
        return;
    }

    cout << left << setw(9) << "Venta" << setw(7) << "Pizza" << setw(13) << "Categoria"
         << right << setw(8) << "Unidades" << "   " << "Fecha" << endl;
    cout << string(50, '-') << endl;

    ventas->esCabeza();
    while (ventas->esActual()) {
        Venta v = ventas->valorActual();
        cout << left  << setw(9) << v.id_venta << setw(7) << v.cod_pizza << setw(13) << v.categoria
             << right << setw(8) << v.unidades << "   " << fechaATexto(v.fecha_venta) << endl;
        ventas->esSiguiente();
    }
}

// Datos de una venta en formato ficha
void mostrarVenta(Venta v) {
    int i = indicePizza(v.cod_pizza);
    cout << "  Id venta : " << v.id_venta << endl;
    cout << "  Pizza    : " << v.cod_pizza << " (" << NOMBRES_PIZZA[i] << ")" << endl;
    cout << "  Categoria: " << v.categoria << endl;
    cout << "  Unidades : " << v.unidades << endl;
    cout << "  Fecha    : " << fechaATexto(v.fecha_venta) << endl;
}


/* ############################################################################
 *  5. OPCIONES DEL MENU
 * ######################################################################### */

// Opcion 4: buscar una venta (no modifica nada)
void buscarVenta(Arbol &centros, string idVenta) {
    Centro *c = centros.centroDeVenta(idVenta);
    if (c == NULL) {
        cout << "No existe ninguna venta con id " << idVenta << endl;
        return;
    }

    Venta v;
    c->lista_ventas->buscarVenta(idVenta, v);
    cout << "Venta encontrada en el centro " << c->id_centro << " (" << c->localidad << "):" << endl;
    mostrarVenta(v);
}

// Opcion 5: extraer (eliminar) una venta de la lista de su centro
void extraerVenta(Arbol &centros, string idVenta) {
    Centro *c = centros.centroDeVenta(idVenta);
    if (c == NULL) {
        cout << "No existe ninguna venta con id " << idVenta << ". No se modifica nada." << endl;
        return;
    }

    Venta v;
    c->lista_ventas->extraerVenta(idVenta, v);
    cout << "Venta extraida del centro " << c->id_centro << ":" << endl;
    mostrarVenta(v);
}

// Opcion 6: mover una venta al final de la lista de otro centro
void trasladarVenta(Arbol &centros, string idVenta, int idDestino) {
    Centro *origen  = centros.centroDeVenta(idVenta);
    Centro *destino = centros.buscarCentro(idDestino);

    // Primero se comprueban TODOS los errores; si hay alguno no se toca nada
    if (origen == NULL) {
        cout << "No existe ninguna venta con id " << idVenta << ". No se traslada." << endl;
        return;
    }
    if (destino == NULL) {
        cout << "No existe el centro destino " << idDestino << ". No se traslada." << endl;
        return;
    }
    if (origen == destino) {
        cout << "La venta ya pertenece al centro " << idDestino << ". No se traslada." << endl;
        return;
    }

    Venta v;
    origen->lista_ventas->extraerVenta(idVenta, v);   // sale de la lista de origen
    v.id_centro = idDestino;                          // se actualiza su centro
    destino->lista_ventas->insertarNodo(v, 'f');      // entra al final del destino

    cout << "Venta " << idVenta << " trasladada del centro " << origen->id_centro
         << " al centro " << destino->id_centro << endl;
}

// Opcion 8 (y arranque del programa): genera un lote, lo muestra,
// espera Enter, lo reparte y muestra el estado del arbol
void generarYDistribuir(Arbol &centros, Lista &nuevas, int &contadorVentas) {
    if (!generarVentas(nuevas, centros, contadorVentas)) {
        cout << "No hay centros en el arbol: no se pueden generar ventas." << endl;
        return;
    }

    mostrarVentasNuevas(nuevas);
    cout << "Pulse Enter para distribuir las ventas" << endl;
    esperarEnter();

    distribuirVentas(nuevas, centros);
    mostrarResumenArbol(centros, "Ventas distribuidas. Estado del arbol:");
}


/* ############################################################################
 *  6. LECTURA DE TECLADO
 *  Despues de leer siempre se descarta el resto de la linea (el Enter),
 *  asi el siguiente getline / cin.get no se encuentra un '\n' pendiente.
 * ######################################################################### */

int leerEntero(string mensaje) {
    int n;
    cout << mensaje;
    while (!(cin >> n)) {               // si no se ha escrito un numero...
        cin.clear();                    // ...se limpia el error de cin
        cin.ignore(1000, '\n');         // ...se tira lo escrito
        cout << "Valor no valido. " << mensaje;
    }
    cin.ignore(1000, '\n');             // se tira el Enter que queda
    return n;
}

// getline lee la linea entera, asi funcionan localidades como "Tres Cantos"
string leerTexto(string mensaje) {
    string s;
    cout << mensaje;
    getline(cin, s);
    return s;
}

void esperarEnter() {
    cin.get();
}
