//centros organizados en árboles binarios de búsqueda
//cada nodo del árbol tiene datos del centro y una lista enlazada con sus ventas
//no se permiten vectores, lists, sets, maps, queues, plantillas...

#ifndef NAPOLI_H
#define NAPOLI_H

#include <string>

using namespace std;

struct Fecha {

};

struct Venta {
    int id_centro;
    string id_venta; //letra V seguida de cinco cifras
    string cod_pizza;
    string categoria; //categoria de la pizza
    int unidades; //entre 1 y 20
    Fecha fecha_venta; //fecha válida en formato DD-MM-2026
};

class NodoV {
private:
    Venta venta;
    NodoV *siguiente;
    NodoV *anterior;
    friend class Lista;
public:
    NodoV(Venta v, NodoV *anterior = nullptr, NodoV *siguiente = nullptr) : venta (v), anterior(anterior), siguiente(siguiente) {}
};

typedef NodoV *pVenta;

class Lista {
private:
    pVenta cabeza;
    pVenta actual;
    pVenta final;
public:
    Lista() {cabeza=actual=final=NULL;};
    ~Lista();
    //Lista(const Lista &) = delete;
    //Lista &operator=(const Lista &) = delete;
    void insertar(Venta v, char c); //puede que aquí haga falta otro parámetro, la posición de inserción 
    void eliminar_venta(Venta v); //o se elimina por posición?
    bool esVacia();
    bool esActual();
    Venta getCabeza();
    Venta getActual();
    Venta getFinal();
    void recorrerLista();
    void esCabeza();
    void esFinal();
    void esSiguiente();
    void esAnterior();
    void generarVentas();
    int contar();
    void mostrar();
};

struct Centro {
    int id_centro; //único, tres cifras
    string localidad; //Móstoles, Alcalá, Leganés, Fuenlabrada, Getafe, Alcorcón. Torrejón, Parla, Alcobendas, Coslada, Pozuelo, Rivas, Valdemoro, Majadahonda, Aranjuez, Arganda, Boadilla, Pinto, Colmenar, Tres Cantos
    Lista *lista_ventas; //lista enlazada, ES UN PUNTERO PARA QUE FUNCIONE TODO BIEN
};

//cambiar, porque tiene que ser un nodo de árbol, no lista
class NodoC {
private:
    Centro centro;
    NodoC *izquierdo;
    NodoC *derecho;
    friend class Arbol;
public:
    //MEMORIA: aquí hubo un problema con pasar el centro al constructor del Nodo, ya que centro usa listas y listas no permite copias...
    //DUDA: dos soluciones: permito copias o creo el centro ya aqui, pasandole al nodo int id y localidad, asignando los valores dentro, así: centro.id_centro = id; 
    NodoC(Centro c, NodoC *izq = nullptr, NodoC *der = nullptr) : centro (c), izquierdo(izq), derecho(der) {}
};

typedef NodoC *pCentro;

class Arbol {
private:
    NodoC *raiz;
    NodoC *actual;
    int contador;
    int altura;
public:
    Arbol() : raiz(NULL), actual(NULL) {}
    ~Arbol();
    void Insertar(Centro c); //insertar en arbol ordenado
    void Borrar(Centro c);
    bool Buscar (Centro c);
    bool esVacio(NodoC *r); //comprobar si el arbol esta vacio, DUDA: por que necesita parametros? no puedo simplemente mirar si la raiz apunta a null?
    bool esHoja(NodoC *r); //comprobar si es un nodo hoja
    const int NumeroNodos(); //DUDA: por que es constante?
    const int AlturaArbol();
    void Raiz();
    // Aplicar una funci�n a cada elemento del �rbol:
    void InOrden(void (*func)(int&), NodoC *nodo=NULL, bool r=true);
    void PreOrden(void (*func)(int&), NodoC *nodo=NULL, bool r=true);
    void PostOrden(void (*func)(int&), NodoC *nodo=NULL, bool r=true);
    void generarCentros();
    void mostrar();
    void insertarCentro(Centro c);
private: //entender esos tres...
    void Podar(NodoC* &);
    void auxContador(NodoC*);
    void auxAltura(NodoC*, int);
};

int calcularSecuenciaAleatoria(int x);
int generarIdCentro(int contador);
string generarIdVenta();
Centro generarCentro();
Venta generarVenta();
void distribuir(Lista ventas, Arbol centros);

/*
Catálogo de pizzas:
Código  Pizza           Categoría
------------------------------------
NP01    Margarita       Tradicional
NP02    Marinara        Tradicional 
NP03    Barbacoa        Carne
NP04    Pollo BBQ       Carne
NP05    Vegetal         Verduras
NP06    Espinacas       Verduras
NP07    Cuatro quesos   Quesos
NP08    Gorgonzola      Quesos
*/

#endif