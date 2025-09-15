#include "EjerciciosListas.h"
#include "Definiciones.h"


//Funcion Auxiliar
//Pre: Recibe una lista y un int
//Pos: Inserta al inicio de la lista el int
void insInicio(int x,NodoLista* &l){
    NodoLista* nuevo= new NodoLista;
    nuevo->dato=x;
    nuevo->sig=l;
    l=nuevo;
}

//Funcion Auxiliar
//Pre: Recibe una lista
//Pos: Elimina el primer nodo
void elimInicio(NodoLista* l){
    if (l==NULL){
        return;
    }
    NodoLista* aBorrar=l;
    l=l->sig;
    delete aBorrar;
    aBorrar=NULL;
}

//Funcion Auxiliar
//Pre: Recibe una lista y un int
//Pos: Inserta al final de la lista el int
void insFinal(int x,NodoLista* &l){
    if(l==NULL){
        insInicio(x,l);
    }else{
        insFinal(x,l->sig);
    }
}

//Funcion Auxiliar
//Pre: Recibe una lista y un int
//Pos: Inserta el int ordenadamente en la lista
void insOrdenado(int x, NodoLista* &l){
    if(l==NULL){
        insInicio(x,l);
    }else if( ( l->dato ) > x){
        insInicio(x,l);
    }else{
        insOrdenado(x,l->sig);
    }
}

NodoLista* invertirParcial(NodoLista* l){ //obligatorio
    NodoLista* ret=NULL;
    if (l == NULL || l->sig == NULL) {
            return ret;
        }

    while (l->sig != NULL){
        insInicio(l->dato, ret);
        l=l->sig;
    }
    return ret;
}

void eliminarNesimoDesdeElFinal(NodoLista*& lista, int &n)  //obligatorio
{
    if( lista == NULL){
        return;
    }
    
    eliminarNesimoDesdeElFinal( lista->sig, n );
    n=n-1;
    
    if (n == 0){
        NodoLista* aEliminar = lista;
        lista = lista->sig;
        delete aEliminar;
    }
}

NodoLista* listaOrdenadaInsertionSort(NodoLista* l) //obligatorio
{
    NodoLista* ret=nullptr;
    while( l != NULL ){
        insOrdenado(l->dato, ret);
        l=l->sig;
        
    }
	return ret;
}

void listaOrdenadaSelectionSort(NodoLista*& l){ //obligatorio
    NodoLista* aux=l;
    
    while (aux != NULL){
        NodoLista* minimo= aux;
        NodoLista* proximo= minimo->sig;
        
        while( proximo != NULL){
            if (proximo->dato < minimo->dato){
                minimo=proximo;
            }
            proximo = proximo->sig;
        }
        
        int cambio = aux->dato;
        aux->dato = minimo->dato;
        minimo->dato = cambio;
        aux=aux->sig;
    }
}
	

NodoLista* intercalarIter(NodoLista* l1, NodoLista* l2){  //obligatorio
    NodoLista* nuevo= NULL;
    NodoLista* ult= NULL;
    
    
    while (l1 || l2){
        NodoLista* aux= new NodoLista;
        if(l1 && l2){
            if (l1->dato < l2->dato){
                aux->dato= l1->dato;
                l1=l1->sig;
            }else{
                aux->dato= l2->dato;
                l2=l2->sig;
            }
        } else if (l1){
            aux->dato=l1->dato;
            l1=l1->sig;
        }else { //solo queda l2
            aux->dato=l2->dato;
            l2=l2->sig;
        }
        
        aux->sig=NULL;
        if (!nuevo) {
            nuevo=aux;
            ult=aux;
        } else {
            ult->sig=aux;
            ult=aux;
        }
    }
        return nuevo;
}

NodoLista* intercalarRec(NodoLista* l1, NodoLista* l2){ //obligatorio
   
    if (!l1 && !l2) return NULL;
    
    if (!l1) {
        NodoLista* nuevo = new NodoLista;
        nuevo->dato= l2->dato;
        nuevo->sig= intercalarRec(l1, l2->sig);
        return nuevo;
    } else if (!l2) {
        NodoLista* nuevo = new NodoLista;
        nuevo->dato= l1->dato;
        nuevo->sig= intercalarRec(l1->sig, l2);
        return nuevo;
    }

    NodoLista* nuevo= new NodoLista;
    
    if (l1->dato < l2->dato){
        nuevo->dato= l1->dato;
        nuevo->sig= intercalarRec(l1->sig,l2);
    }else{
        nuevo->dato= l2->dato;
        nuevo->sig = intercalarRec(l1,l2->sig);
    }
	return nuevo;
}

NodoLista* insComFin(NodoLista* l, int x){ //opcional
    NodoLista* nuevo=NULL;
    
    insInicio(x,nuevo);
    while (l != NULL) {
        insInicio(l->dato ,nuevo);
        l=l->sig;
    }
    insInicio(x,nuevo);
    
    
	return nuevo;
}

//Funcion Auxiliar
//Pre: Recibe una lista y un int
//Pos: Avanza el puntero de la lista hasta cambiar de valor
void avanzarHastaCambiarNum (int valor, NodoLista* &l){
    while ( l && l->dato == valor){
        l=l->sig;
    }
}

NodoLista* exor(NodoLista* l1, NodoLista* l2){ //obligatorio
    NodoLista* nueva=NULL;
    NodoLista* ult=NULL;
    
    while (l1 || l2){
        int x;
        bool entro=false;
        
        if ( l1 && l2 ){
            if ( l1->dato < l2->dato){
                x= l1->dato;
                avanzarHastaCambiarNum(x,l1);
            } else if(l1->dato > l2->dato){
                x= l2->dato;
                avanzarHastaCambiarNum(x,l2);
            } else{
                x= l1->dato;
                avanzarHastaCambiarNum(x,l1);
                avanzarHastaCambiarNum(x,l2);
                entro= true;
            }
        } else if (l1){
            x= l1->dato;
            avanzarHastaCambiarNum(x,l1);
        } else{
            x= l2->dato;
            avanzarHastaCambiarNum(x,l2);
        }
        
        if (!entro) {
            NodoLista* aux = new NodoLista;
            aux->dato = x;
            aux->sig = nullptr;
            
            if (!nueva) {
                nueva = aux;
                ult = aux;
            } else {
                ult->sig = aux;
                ult = aux;
            }
        }
    }
    return nueva;
}

void eliminarDuplicadosListaOrdenadaDos(NodoLista*& l) { //obligatorio
    
    NodoLista* actual=l;
    NodoLista* anterior=NULL;

    while (actual){
        NodoLista* aux = actual;
        int valor= actual->dato;
        int cant= 0;
        while( aux && aux->dato == valor){
            aux=aux->sig;
            cant++;
        }
        //voy a eliminar ya que un numero aparece mas de una vez
        if (cant>1){
            //actual->dato= valor, y aux->dato= ? o
            while (actual != aux) {
                NodoLista* aBorrar = actual;
                actual = actual->sig;
                delete aBorrar;
            }

            // me traigo a anterior a donde quedo aux
            if (anterior == NULL) {
                l = aux;
            } else {
                anterior->sig = aux;
            }
        }else{ //me muevo con los dos
            anterior = actual;
            actual = actual->sig;
        }
    }
}

bool palindromo(NodoLista* l) //opcional
{
	// IMPLEMENTAR SOLUCION
	return false;
}

void eliminarSecuencia(NodoLista* &l, NodoLista* secuencia){ //obligatorio
    
    if (l == NULL || secuencia == NULL) {
        return;
    }

    NodoLista* actual = l;
    NodoLista* anterior=NULL;
    
    while (actual) {
        NodoLista* aux = actual;
        NodoLista* sec = secuencia;
        while (aux && sec && (aux->dato == sec->dato)) {
            aux = aux->sig;
            sec = sec->sig;
        }
        
        if (sec == NULL){ //quiere decir que recorrimos toda la secuencia y esta existe.
            if (anterior == NULL) {
                l = aux; // la secuencia estaba al inicio y movemos el puntero l a donde termino la secuencia.
            } else {
                anterior->sig = aux;
            }
            while (actual != aux) {
                NodoLista* aBorrar = actual;
                actual = actual->sig;
                delete aBorrar;
            }
            return; //evita que se borre la secuencia mas de una vez, como en el caso de prueba 8
        }else{
            anterior = actual;
            actual = actual->sig;
        }
    }
     
}


void moverNodo(NodoLista* &lista, unsigned int inicial, unsigned int final ){ //opcional
	// IMPLEMENTAR SOLUCION
}
