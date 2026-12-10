//centros organizados en árboles binarios de búsqueda
//cada nodo del árbol tiene datos del centro y una lista enlazada con sus ventas
//no se permiten vectores, lists, sets, maps, queues, plantillas...

#ifndef NAPOLI_H
#define NAPOLI_H

#include <string>

using namespace std;

#define N_CENTROS 10     
#define N_VENTAS  30      

const int N_PIZZAS = 8; 
const int N_LOCALIDADES = 20; 

const string CODIGOS_PIZZA[N_PIZZAS] = {"NP01", "NP02", "NP03", "NP04", "NP05", "NP06", "NP07", "NP08"}; 
const string NOMBRES_PIZZA[N_PIZZAS] = {"Margarita", "Marinara", "Barbacoa", "Pollo BBQ", "Vegetal", "Espinacas", "Cuatro quesos", "Gorgonzola"}; 
const string CATEGORIAS_PIZZA[N_PIZZAS] = {"Tradicional", "Tradicional", "Carne", "Carne", "Verduras", "Verduras", "Quesos", "Quesos"}; 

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

    int contarVentas(); 
    int contarUnidades(); 
    bool buscarVenta(string idVenta, Venta &v); 
    bool extraerVenta(string idVenta, Venta &v); 
    void sumarUnidadesPorPizza(int unidadesPizza[]); 
};

struct Centro {
    int id_centro;  //tres cifras, unico
    string localidad;
    Lista *lista_ventas; //lista enlazada, ES UN PUNTERO PARA QUE FUNCIONE TODO BIEN (al copiar el Centro solo se copia la direccion) 
};

class NodoC {
private:
    Centro centro;
    NodoC *izquierdo;
    NodoC *derecho;
    friend class Arbol;
public:
    NodoC(Centro c, NodoC *izq = NULL, NodoC *der = NULL) :
        centro(c), izquierdo(izq), derecho(der) {}

    ~NodoC() {delete centro.lista_ventas;}
};

typedef NodoC *pCentro;

class Arbol {
private:
    pCentro raiz;
    pCentro actual;
    int contador;   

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
    bool Vacio(pCentro r); //DUDA: por que necesita parametro? no basta con mirar la raiz?
    bool EsHoja(pCentro r);
    int NumeroNodos(); //DUDA: en el codigo del profe era const int, por que? 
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
