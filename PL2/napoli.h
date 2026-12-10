/*
TO DO LIST:
- dejar los comentarios de dudas que tenía en la version anterior, si tienen sentido aqui, asi se ve que estaba pensando y trabajando 
- no me gusta borrar actual en Lista, porque es como es? 
- entender si son necesarias estas dos líneas: Lista(const Lista &) = delete;
    Lista &operator=(const Lista &) = delete;
- por que al destruir el nodo del arbol se elimina solo la lista de la venta, no la venta entera?
- que es el nodo en las funciones privadas del arbol? y en general entender esas funciones
- como funciona lo de = delete?
- por que vacio y eshoja en arbol no tienen parametro con estrellita como en el codigo de profesor?
- en mostrar resumen arbol, que es titulo?
- en metodos essiguiente y esanterior, que pasa si el nodo actual esta en algun extremo? o si solo hay un nodo? devuelve null y ya?
- verificar que todos los includes en napoli.cpp y main.cpp son necesarios y que hacen 
- que significa que algo es o no una hoja
- borrar formateo demasiado artificial, yo no escribo perfectamente y no alineo con tabs y espacios cuando no es necesario (por ejemplo al asignar cosas) -> ya lo hice, pero igual se me habia olvidado en algun lado ponerlo de manera natural
- para que sirve y como funciona InOrden?
- cuando se imprime por pantalla las estadisticas de todos los centros, que es lo de right y left y string(45, -)?
- el profe pide que se puedan generar maximo 20 pizzas y que las ventas sean del ano 2026 o esas constricciones no son reales? el año por ejemplo lo amplie
- cambiar generarCentros, no quiero algoritmos de desordenacion, basta con tener una lista de localidades disponibles, generar un numero aleatorio entre 1 y la cantidad de localidades y elegir la localidad, proceder asi, creo que se pueden repetir localidades, verdad? puede haber varias pizzerias en alcala por ejemplo, asi que no tengo que preocuparme por generar localidades diferentes, si aleatoriamente se crean dos pizzerias en la misma localidad, no pasa nada, tienen id diferentes, son centros diferentes
- como se que al terminar la ejecucion se eliminaran los arboles y todo? es la opcion 0?
*/

#ifndef NAPOLI_H
#define NAPOLI_H

#include <string>

using namespace std;

#define N_CENTROS 10     
#define N_VENTAS  30      

const int N_PIZZAS = 8; //NUEVA
const int N_LOCALIDADES = 20; //NUEVA

const string CODIGOS_PIZZA[N_PIZZAS] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"}; //NUEVA
const string NOMBRES_PIZZA[N_PIZZAS] = {"Margarita", "Marinara", "Barbacoa", "Pollo BBQ", "Vegetal", "Espinacas", "Cuatro quesos", "Gorgonzola"}; //NUEVA
const string CATEGORIAS_PIZZA[N_PIZZAS] = {"Tradicional", "Tradicional", "Carne", "Carne", "Verduras", "Verduras", "Quesos", "Quesos"}; //NUEVA

// Sin tildes porque en setw pueden descuadrar la tabla 
const string LOCALIDADES[N_LOCALIDADES] = {"Mostoles", "Alcala de Henares", "Leganes", "Fuenlabrada",
                                           "Getafe", "Alcorcon", "Torrejon de Ardoz", "Parla",
                                           "Alcobendas", "Coslada", "Pozuelo", "Rivas",
                                           "Valdemoro", "Majadahonda", "Aranjuez", "Arganda",
                                           "Boadilla", "Pinto", "Colmenar", "Tres Cantos"};

struct Fecha {
    int dia;
    int mes;
    int anio;
};

struct Venta {
    int id_centro;   
    string id_venta;    // "V" + cinco cifras, unico
    string cod_pizza;   
    string categoria;   // segun el codigo de pizza
    int unidades;    
    Fecha fecha_venta; 
};
class NodoV {
private:
    Venta venta;
    NodoV *siguiente;
    NodoV *anterior;
    friend class Lista;  
public:
    NodoV(Venta v, NodoV *sig = NULL, NodoV *ant = NULL) {
        venta = v;
        siguiente = sig;
        anterior= ant;
    }
};

typedef NodoV *pVenta;

class Lista {
private:
    pVenta cabeza, final, actual;   

    //NUEVA: quitado borrarActual(), su codigo esta ahora dentro de extraerVenta

public:
    Lista() { cabeza = actual = final = NULL; }
    ~Lista();

    Lista(const Lista &) = delete;
    Lista &operator=(const Lista &) = delete;

    void insertarNodo(Venta v, char c);   // c = 'f' final, 'p' principio
    void borrarNodo(char c);              
    bool listaVacia();
    void esCabeza();                      
    void esFinal();                    
    void esSiguiente();            
    void esAnterior();        
    bool esActual(); 
    Venta valorActual();   

    int contarVentas(); //numero de nodos //NUEVA
    int contarUnidades(); //suma de unidades //NUEVA
    bool buscarVenta(string idVenta, Venta &v); //no modifica la lista //NUEVA
    bool extraerVenta(string idVenta, Venta &v); //la saca y la devuelve en v //NUEVA
    void sumarUnidadesPorPizza(int unidadesPizza[]); //acumula unidades por pizza //NUEVA
};

struct Centro {
    int id_centro;  //tres cifras, unico
    string localidad;
    Lista *lista_ventas; //lista enlazada, ES UN PUNTERO PARA QUE FUNCIONE TODO BIEN (al copiar el Centro solo se copia la direccion) //NUEVA
};

class NodoC {
private:
    Centro centro;
    NodoC *izquierdo;
    NodoC *derecho;
    friend class Arbol;
public:
    //MEMORIA: hubo un problema al pasar el centro al constructor del nodo, ya que centro usa listas y las listas no permiten copias //NUEVA
    //DUDA: dos soluciones: permitir copias o crear el centro ya aqui -> elegido: Centro guarda un PUNTERO a la lista e Insertar crea la lista //NUEVA
    NodoC(Centro c, NodoC *izq = NULL, NodoC *der = NULL) :
        centro(c), izquierdo(izq), derecho(der) {}

    // Al destruir el nodo se destruye tambien su lista de ventas
    ~NodoC() {delete centro.lista_ventas;}
};

typedef NodoC *pCentro;

class Arbol {
private:
    pCentro raiz;
    pCentro actual;
    int contador;   

    //DUDA: entender estas funciones privadas -> son auxiliares recursivas, "nodo" es la raiz del subarbol que estan recorriendo //NUEVA
    void Podar(pCentro &nodo);
    void auxContador(pCentro nodo);
    pCentro auxPosicion(pCentro nodo, int &k);
    pCentro auxCentroDeVenta(pCentro nodo, string idVenta);
    void auxEstadisticas(pCentro nodo, int unidadesPizza[], int &totalVentas,
                            int &totalPizzas, pCentro &mejorCentro, int &maxPizzas);

public:
    Arbol(): raiz(NULL), actual(NULL), contador(0) {}
    ~Arbol();
    Arbol(const Arbol &) = delete;
    Arbol &operator=(const Arbol &) = delete;
    bool Insertar(int id, string localidad);  //false si el id ya existe
    bool Borrar(int id); //false si no existe
    bool Buscar(int id); //true si existe
    bool Vacio(pCentro r); //DUDA: por que necesita parametro? no basta con mirar la raiz? -> se usa con cualquier nodo (actual, padre...), no solo la raiz //NUEVA
    bool EsHoja(pCentro r);
    int NumeroNodos(); //DUDA: en el codigo del profe era const int, por que? -> un const en un int devuelto no aporta nada, por eso se quito //NUEVA
    void InOrden(void (*func)(Centro &), pCentro nodo = NULL, bool r = true);

    Centro *buscarCentro(int id);              
    Centro *centroDeVenta(string idVenta);     
    int idCentroAleatorio();              
    void mostrarEstadisticas();
};

int calcularSecuenciaAleatoria(int x);
int generarIdCentro(Arbol &centros);
string generarIdVenta(int contador);
Fecha generarFecha();
Venta generarVenta(Arbol &centros, int &contadorVentas);
void generarCentros(Arbol &centros);
bool generarVentas(Lista &nuevas, Arbol &centros, int &contadorVentas);
void distribuirVentas(Lista &nuevas, Arbol &centros);
string fechaATexto(Fecha f);
int indicePizza(string codigo);

void mostrarResumenCentro(Centro &c);
void mostrarResumenArbol(Arbol &centros, string titulo);
void mostrarVentasNuevas(Lista &nuevas);
void mostrarVentasCentro(Arbol &centros, int id);
void mostrarVenta(Venta v);
void buscarVenta(Arbol &centros, string idVenta);
void extraerVenta(Arbol &centros, string idVenta);
void trasladarVenta(Arbol &centros, string idVenta, int idDestino);
void generarYDistribuir(Arbol &centros, Lista &nuevas, int &contadorVentas);

int leerEntero(string mensaje);
string leerTexto(string mensaje);

#endif // NAPOLI_H
