#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
//NUEVA: quitado #include <cctype> (solo era para toupper, que ya no se usa)
#include <stdexcept>

#include "napoli.h"

using namespace std;

//destructor: recorre la lista desde la cabeza liberando cada nodo
Lista::~Lista() {
    pVenta aux;
    esCabeza();
    while (cabeza) {
        aux = cabeza; //guardo el nodo que voy a borrar //NUEVA
        cabeza = cabeza->siguiente; // avanzo antes de borrarlo
        delete aux;
    }
    //DUDA: diferencia entre NULL y nullptr? -> nullptr es mas correcto en C++ moderno, aqui se usa NULL como en el codigo del profe //NUEVA
    cabeza = NULL;
    actual = NULL;
    final = NULL; //NUEVA
}

// Inserta una venta por el final ('f') o por el principio ('p')
void Lista::insertarNodo(Venta v, char c) {
    //DUDA: y la insercion en el medio? hace falta? -> no, las ventas siempre se insertan por el final (o el principio) //NUEVA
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

//NUEVA: borrarActual() eliminada, su codigo esta ahora dentro de extraerVenta

bool Lista::listaVacia() {
    //DUDA: no hace falta verificar actual ni final, verdad? -> no, si cabeza es NULL la lista esta vacia //NUEVA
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

//DUDA: se elimina por id o por posicion? -> por id: buscarVenta deja actual sobre el nodo y se borra ese nodo //NUEVA
bool Lista::extraerVenta(string idVenta, Venta &v) {
    if (!buscarVenta(idVenta, v)) return false; 
    if (actual == cabeza) borrarNodo('p'); //NUEVA es el primero: se reutiliza borrarNodo
    else if (actual == final) borrarNodo('f'); //NUEVA es el ultimo: se reutiliza borrarNodo
    else { //NUEVA nodo del medio: sus vecinos se enlazan entre ellos saltandose a actual
        actual->anterior->siguiente = actual->siguiente; //NUEVA
        actual->siguiente->anterior = actual->anterior; //NUEVA
        delete actual; //NUEVA
    } //NUEVA
    actual = NULL; //NUEVA el nodo ya no existe, el cursor no puede apuntar a el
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

bool Arbol::Insertar(int id, string localidad) {
    pCentro padre = NULL;

    actual = raiz;
    while (!Vacio(actual) && id != actual->centro.id_centro) {
        padre = actual;
        if (id > actual->centro.id_centro) {actual = actual->derecho;}
        else {actual = actual->izquierdo;}
    }

    if (!Vacio(actual)) return false;

    Centro c;
    c.id_centro = id;
    c.localidad = localidad;
    c.lista_ventas = new Lista();

    if (Vacio(padre)) raiz = new NodoC(c);         
    else if (id < padre->centro.id_centro) padre->izquierdo = new NodoC(c);
    else padre->derecho = new NodoC(c);

    return true;
}

bool Arbol::Borrar(int id) {
    pCentro padre = NULL;
    pCentro nodo;
    Centro aux; //NUEVA

    actual = raiz;
    while (!Vacio(actual)) {
        if (id == actual->centro.id_centro) {           
            if (EsHoja(actual)) {                     
                if (padre) {
                    if (padre->derecho == actual) padre->derecho = NULL;
                    else if (padre->izquierdo == actual) padre->izquierdo = NULL;
                }
                else raiz = NULL;                       

                delete actual;      
                actual = NULL;
                return true;
            }
            else {                                      
                padre = actual;
                if (actual->derecho) {                  
                    nodo = actual->derecho;
                    while (nodo->izquierdo) {
                        padre = nodo;
                        nodo = nodo->izquierdo;
                    }
                }
                else {                                  
                    nodo = actual->izquierdo;
                    while (nodo->derecho) {
                        padre = nodo;
                        nodo = nodo->derecho;
                    }
                }

                aux = actual->centro;
                actual->centro = nodo->centro;
                nodo->centro = aux;
                actual = nodo;
            }
        }
        else {                                         
            padre = actual;
            if (id > actual->centro.id_centro) actual = actual->derecho;
            else actual = actual->izquierdo;
        }
    }
    return false;                                       
}

bool Arbol::Buscar(int id) {
    actual = raiz;
    while (!Vacio(actual)) {
        if (id == actual->centro.id_centro) return true;
        else if (id > actual->centro.id_centro) actual = actual->derecho;
        else actual = actual->izquierdo;
    }
    return false;
}

Centro *Arbol::buscarCentro(int id) {
    if (Buscar(id)) return &(actual->centro); 
    return NULL;
}

int Arbol::NumeroNodos() {
    contador = 0;
    if (!Vacio(raiz)) auxContador(raiz);  
    return contador;
}

void Arbol::auxContador(pCentro nodo) {
    contador++;
    if (nodo->izquierdo) auxContador(nodo->izquierdo);
    if (nodo->derecho) auxContador(nodo->derecho); //NUEVA
}

void Arbol::InOrden(void (*func)(Centro &), pCentro nodo, bool r) {
    if (raiz == NULL) { cout << "Arbol vacio" << endl; return; }
    if (r) nodo = raiz;
    if (nodo->izquierdo) InOrden(func, nodo->izquierdo, false);
    func(nodo->centro);
    if (nodo->derecho) InOrden(func, nodo->derecho, false);
}

pCentro Arbol::auxPosicion(pCentro nodo, int &k) {
    if (nodo == NULL) return NULL;

    pCentro encontrado = auxPosicion(nodo->izquierdo, k);   
    if (encontrado != NULL) return encontrado;

    if (k == 0) return nodo;                                
    k--;

    return auxPosicion(nodo->derecho, k);               
}

int Arbol::idCentroAleatorio() {
    int n = NumeroNodos();
    if (n == 0) return -1;                        

    int k = calcularSecuenciaAleatoria(n);        
    return auxPosicion(raiz, k)->centro.id_centro;
}

//busca que centro tiene en su lista idVenta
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

//estadistica de un centro
void Arbol::auxEstadisticas(pCentro nodo, int unidadesPizza[], int &totalVentas, int &totalPizzas, pCentro &mejorCentro, int &maxPizzas) {
    if (nodo == NULL) return;

    auxEstadisticas(nodo->izquierdo, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);

    Lista *ventas = nodo->centro.lista_ventas;
    int numVentas = ventas->contarVentas();
    int numPizzas = ventas->contarUnidades();

    cout << setw(6) << nodo->centro.id_centro << "  "
         << setw(20) << nodo->centro.localidad //NUEVA
         << setw(8) << numVentas //NUEVA
         << setw(9) << numPizzas << endl;

    totalVentas += numVentas;
    totalPizzas += numPizzas;
    ventas->sumarUnidadesPorPizza(unidadesPizza);

    if (numPizzas > maxPizzas) {         
        maxPizzas = numPizzas;
        mejorCentro = nodo;
    }

    auxEstadisticas(nodo->derecho, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);
}

//estadisticas de todos los centros
void Arbol::mostrarEstadisticas() {
    int unidadesPizza[N_PIZZAS] = {0};   
    int totalVentas = 0;
    int totalPizzas = 0;
    int maxPizzas = 0;
    pCentro mejorCentro = NULL;

    cout << endl << "ESTADISTICAS DE LOS CENTROS" << endl;
    cout << setw(6) << "ID" << "  " << setw(20) << "Localidad" //NUEVA
         << setw(8) << "Ventas" << setw(9) << "Pizzas" << endl; //NUEVA
    cout << "---------------------------------------------" << endl; //NUEVA

    if (Vacio(raiz)) cout << "No hay centros en el arbol" << endl;
    else auxEstadisticas(raiz, unidadesPizza, totalVentas, totalPizzas, mejorCentro, maxPizzas);

    cout << "---------------------------------------------" << endl; //NUEVA
    cout << setw(28) << "TOTAL" << setw(8) << totalVentas << setw(9) << totalPizzas << endl << endl;

    if (totalPizzas == 0) {
        cout << "No hay ventas: no es posible determinar la pizza mas vendida ni el centro con mas pizzas vendidas." << endl;
        return;
    }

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

int calcularSecuenciaAleatoria(int x) {
    return rand() % x;
}

//antes: "recorrer arbol y verificar que el id no existe ya" -> lo hace Buscar en el while //NUEVA
int generarIdCentro(Arbol &centros) {
    int id;
    do {
        id = 100 + calcularSecuenciaAleatoria(900);
    } while (centros.Buscar(id));
    return id;
}

//DUDA: no se pueden usar contadores globales para estadisticas, pero para el id de venta si? -> si, no es una estadistica y no es global (vive en el main) //NUEVA
string generarIdVenta(int contador) {
    return "V" + to_string(10000 + contador);
}


Fecha generarFecha() {
    int diasMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; //ignoro años bisiestos, nunca aparecerá 29 de febrero
    Fecha f;
    f.anio = 2026; //NUEVA el enunciado exige formato DD-MM-2026 (antes: 2015 + aleatorio(12))
    f.mes = 1 + calcularSecuenciaAleatoria(12); //NUEVA
    f.dia  = 1 + calcularSecuenciaAleatoria(diasMes[f.mes - 1]); 
    return f;
}

Venta generarVenta(Arbol &centros, int &contadorVentas) {
    Venta v;
    int pizza = calcularSecuenciaAleatoria(N_PIZZAS);  

    v.id_centro = centros.idCentroAleatorio();
    v.id_venta = generarIdVenta(contadorVentas);
    contadorVentas++;
    v.cod_pizza = CODIGOS_PIZZA[pizza];
    v.categoria = CATEGORIAS_PIZZA[pizza];           
    v.unidades = 1 + calcularSecuenciaAleatoria(20); 
    v.fecha_venta = generarFecha();
    return v;
}

//NUEVA: sin algoritmo de desordenar. Se elige una localidad al azar y, si ya la tiene otro centro inicial, se elige otra
void generarCentros(Arbol &centros) {
    bool usada[N_LOCALIDADES] = {false}; //NUEVA usada[i] = true si LOCALIDADES[i] ya tiene centro
    int pos; //NUEVA

    for (int i = 0; i < N_CENTROS && i < N_LOCALIDADES; i++) {
        do { //NUEVA
            pos = calcularSecuenciaAleatoria(N_LOCALIDADES); //NUEVA posicion entre 0 y 19
        } while (usada[pos]); //NUEVA si ya esta usada, se repite
        usada[pos] = true; //NUEVA
        centros.Insertar(generarIdCentro(centros), LOCALIDADES[pos]); //NUEVA
    }
}

bool generarVentas(Lista &nuevas, Arbol &centros, int &contadorVentas) {
    if (centros.NumeroNodos() == 0) return false; //no se pueden insertar ventas en un arbol vacio 

    for (int i = 0; i < N_VENTAS; i++) {
        nuevas.insertarNodo(generarVenta(centros, contadorVentas), 'f');
    }
    return true;
}

void distribuirVentas(Lista &nuevas, Arbol &centros) {
    while (!nuevas.listaVacia()) {
        nuevas.esCabeza();
        Venta v = nuevas.valorActual();

        Centro *c = centros.buscarCentro(v.id_centro);
        if (c != NULL) c->lista_ventas->insertarNodo(v, 'f');

        nuevas.borrarNodo('p');
    }
}

string fechaATexto(Fecha f) {
    string dia = (f.dia < 10 ? "0" : "") + to_string(f.dia);
    string mes = (f.mes < 10 ? "0" : "") + to_string(f.mes);
    return dia + "-" + mes + "-" + to_string(f.anio);
}

int indicePizza(string codigo) {
    for (int i = 0; i < N_PIZZAS; i++) {
        if (CODIGOS_PIZZA[i] == codigo) return i;
    }
    return -1;
}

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

void mostrarVentasNuevas(Lista &nuevas) {
    cout << "Ventas nuevas:" << endl;
    cout << "|" << setw(11) << "ID Centro|" << setw(10) << "ID Venta|" << setw(8) << "Pizza|"
         << setw(13) << "Categoria|" << setw(10) << "Unidades|" << setw(12) << "Fecha|" << endl;
    cout << "-----------------------------------------------------------------" << endl; //NUEVA

    nuevas.esCabeza();
    while (nuevas.esActual()) {
        Venta v = nuevas.valorActual();
        cout << "|" << setw(10) << v.id_centro << "|" << setw(9) << v.id_venta
             << "|" << setw(7) << v.cod_pizza << "|" << setw(12) << v.categoria
             << "|" << setw(9) << v.unidades << "|" << setw(11) << fechaATexto(v.fecha_venta) //NUEVA
             << "|" << endl;
        nuevas.esSiguiente();
    }
}

void mostrarVentasCentro(Arbol &centros, int id) {
    Centro *c = centros.buscarCentro(id);
    if (c == NULL) {
        cout << "No existe ningun centro con id " << id << endl;
        return;
    }

    cout << endl << "CENTRO " << c->id_centro << " - " << c->localidad << endl;

    Lista *ventas = c->lista_ventas;
    if (ventas->listaVacia()) {
        cout << "El centro no tiene ventas registradas." << endl;
        return;
    }

    cout << setw(7) << "Venta" << setw(7) << "Pizza" << setw(13) << "Categoria" //NUEVA
         << setw(10) << "Unidades" << setw(13) << "Fecha" << endl; //NUEVA
    cout << "--------------------------------------------------" << endl; //NUEVA

    ventas->esCabeza();
    while (ventas->esActual()) {
        Venta v = ventas->valorActual();
        cout << setw(7) << v.id_venta << setw(7) << v.cod_pizza << setw(13) << v.categoria //NUEVA
             << setw(10) << v.unidades << setw(13) << fechaATexto(v.fecha_venta) << endl; //NUEVA
        ventas->esSiguiente();
    }
}

void mostrarVenta(Venta v) {
    int i = indicePizza(v.cod_pizza);
    cout << "  Id venta : " << v.id_venta << endl;
    cout << "  Pizza    : " << v.cod_pizza << " (" << NOMBRES_PIZZA[i] << ")" << endl;
    cout << "  Categoria: " << v.categoria << endl;
    cout << "  Unidades : " << v.unidades << endl;
    cout << "  Fecha    : " << fechaATexto(v.fecha_venta) << endl;
}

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

void trasladarVenta(Arbol &centros, string idVenta, int idDestino) {
    Centro *origen = centros.centroDeVenta(idVenta); //NUEVA
    Centro *destino = centros.buscarCentro(idDestino);

    if (origen == NULL) {
        cout << "No existe ninguna venta con id " << idVenta << endl;
        return;
    }
    if (destino == NULL) {
        cout << "No existe el centro destino " << idDestino << endl;
        return;
    }
    if (origen == destino) {
        cout << "La venta ya pertenece al centro " << idDestino << endl;
        return;
    }

    Venta v;
    origen->lista_ventas->extraerVenta(idVenta, v);   
    v.id_centro = idDestino;                         
    destino->lista_ventas->insertarNodo(v, 'f');      

    cout << "Venta " << idVenta << " trasladada del centro " << origen->id_centro
         << " al centro " << destino->id_centro << endl;
}

void generarYDistribuir(Arbol &centros, Lista &nuevas, int &contadorVentas) {
    if (!generarVentas(nuevas, centros, contadorVentas)) {
        cout << "No hay centros en el arbol: no se pueden generar ventas." << endl;
        return;
    }

    mostrarVentasNuevas(nuevas);
    cout << "Pulse Enter para distribuir las ventas" << endl;
    cin.get();

    distribuirVentas(nuevas, centros);
    mostrarResumenArbol(centros, "Ventas distribuidas. Estado del arbol:");
}



int leerEntero(string mensaje) {
    int n;
    cout << mensaje;
    while (!(cin >> n)) {              
        cin.clear();                    
        cin.ignore(1000, '\n');       
        cout << "Valor no valido. " << mensaje;
    }
    cin.ignore(1000, '\n');             
    return n;
}

string leerTexto(string mensaje) {
    string s;
    cout << mensaje;
    getline(cin, s);
    return s;
}

