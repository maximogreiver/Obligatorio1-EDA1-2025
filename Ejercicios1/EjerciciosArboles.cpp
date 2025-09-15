#include "EjerciciosArboles.h"

//Funcion Auxiliar
//Pre:
//Pos:
int max (int x,int y){
    if (x>y){
        return x;
    }
    return y;
}

int altura(NodoAB* raiz){ //opcional
    if (raiz == NULL) return 0;
    return 1 + max( altura(raiz->izq), altura(raiz->der));
}

bool sonIguales(NodoAB* p, NodoAB* q) { //opcional
    if ( !p && !q){
        return true;
    }
    if ( !p || !q || p->dato != q->dato){
        return false;
    }
    return sonIguales(p->izq,q->izq) && sonIguales(p->der,q->der);
}

bool existeCaminoConSuma(NodoAB* raiz, int sum) { //obligatorio
    if (raiz==NULL){
        if (sum==0){
            return true;
        }else{
            return false;
        }
    }
    sum = sum - raiz->dato;
    if ( !raiz->der){
       return (existeCaminoConSuma(raiz->izq,sum));
    } else if(!raiz->izq){
        return (existeCaminoConSuma(raiz->der,sum));
    }
    return (existeCaminoConSuma(raiz->der,sum)) || (existeCaminoConSuma(raiz->izq,sum));
}

bool esArbolBalanceado(NodoAB *raiz) { //obligatorio
    if (raiz==NULL){
        return true;
    }
    if ( (abs(altura(raiz->izq) - altura(raiz->der)) == 1) ||  (abs(altura(raiz->izq) - altura(raiz->der)) == 0)  ){
        return true && esArbolBalanceado(raiz->izq) && esArbolBalanceado(raiz->der);
    }else{
        return false;
    }
        
    
}
NodoLista* enNivel(NodoAB *a, int k) { // opcional
	// IMPLEMENTAR SOLUCION
	return NULL;
}

int cantNodosEntreNiveles(NodoAB* a, int desde, int hasta) { // opcional
	// IMPLEMENTAR SOLUCION
	return 0;
}


NodoLista* camino(NodoAB *arbol, int x) { //obligatorio
    if (!arbol){
        return NULL;
    }
    int valor= arbol->dato;
    NodoLista* l= new NodoLista;
    l->dato= valor;
    l->sig = NULL;
    
    if(valor==x){
        return l;
    }
    
    NodoLista* resto=NULL;
    if( x < valor){
        resto = camino(arbol->izq, x);
    } else if ( x > arbol->dato){
        resto = camino(arbol->der,x);
    }
    
    if (resto != NULL) {
        l->sig = resto;
        return l;
    } else {
        delete l;  //no encontre el camino y tengo que liberar mem
        return NULL;
    }

}


NodoAB* invertirHastak(NodoAB* a, int k){ //opional
	// IMPLEMENTAR SOLUCION
	return NULL;
}

//Funcion Auxiliar
//Pre: Recibe un arbol
//Pos: Elimina el nodo mas grande
NodoAB* eliminarNodoConMax(NodoAB* &t) {
    if (t->der==NULL) {
        NodoAB* aux=t;
        t=t->izq;
        return aux;       // devuelve el nodo que hay que sacar
    }
    return eliminarNodoConMax(t->der);
}



void borrarNodoRaiz(NodoAB * &A) { //obligatorio
    //casos
    if (A==NULL) return;
    NodoAB* aux;
    if (A->izq== NULL &&A->der == NULL){
        delete A;
        A=NULL;
    } else if(A->izq==NULL||A->der==NULL){ //cubro los casos que solo va para izquiera o derecha
        if (A->izq==NULL) {
            aux= A;
            A =A->der;
            delete aux;
        } else{
            aux= A;
            A =A->izq;
            delete aux;
        }
    }else { //tengo ambas
        //me voy a la izquierda y despues a la derecha a encotrar el mayor de los menores
        NodoAB* rama= eliminarNodoConMax(A->izq);
        A->dato = rama->dato;  
        delete rama;
    }
}

bool sumaABB(NodoAB* a, int n) //opcional
{
	// IMPLEMENTAR SOLUCION
	return false;
}

int sucesor(NodoAB* a, int n){ //obligatorio
    int mayor=a->dato;
    while (a){
        if ( n < a->dato){
            mayor=a->dato;
            a=a->izq;
        }else{
            a=a->der;
        }
    }
    
    if( mayor > n){
        return mayor;
    }else{
        return -1;
    }
    
}

//Funcion Auxiliar
//Pre: Recibe un arbol, el nivel que quiero contar y el que estoy parado
//Pos: Devuelve la cantidad de nodos que hay en ese nivel
int contarNodosPorNivelAB(NodoAB* a, int nivel, int nivelActual) {
    if (a == NULL) return 0; //no sumo

    if (nivelActual == nivel) return 1; //sumo 1
    return contarNodosPorNivelAB(a->izq,nivel,nivelActual+1) +
           contarNodosPorNivelAB(a->der,nivel,nivelActual+1);
}

int nivelMasNodos(NodoAB* raiz, int nivelHasta) { //obligatorio
    if (raiz == NULL || nivelHasta <= 0) {
        return 0;
    }
    int maximo = 0;
    int mejorNivel = 0;

    for (int nivel= 1;nivel<=nivelHasta;nivel++) {
        //se puede hacer desde 1 porque ya se verifico que not null,entonces por lo menos tiene un nodo
        int cant = contarNodosPorNivelAB(raiz, nivel, 1);
        if (cant > maximo) {
            maximo = cant;
            mejorNivel = nivel;
        }
    }

    return mejorNivel;
}

void borrarPares(NodoAB* & a){ //opcional
	// IMPLEMENTAR SOLUCION
}

int alturaAG(NodoAG* raiz) { //opcional
    if (raiz==NULL) return 0;
    return max((1+ alturaAG(raiz->ph)),alturaAG(raiz->sh));
}

//Funcion Auxiliar
//Pre; recibe un arbol y un nivel
//Pos; Suma los valores en los nodos que estan en nivel par, y resta los de nivel impar
int sumaAux(NodoAG* t, int nivel){
    if (t==NULL){
        return 0;
    }
    int suma=0;
    if (nivel % 2 == 0) suma = t->dato;
    if (nivel % 2 == 1) suma = -t->dato;
    suma = suma + sumaAux(t->sh,nivel);
    suma = suma + sumaAux(t->ph,nivel+1);
    
    return suma;
}

int sumaPorNiveles(NodoAG* raiz){ //obligatorio
    return sumaAux(raiz,1);
}

bool esPrefijo(NodoAG *a, NodoLista *l){ //obligatorio
    if(a==NULL && l==NULL ) return true;
    if (l==NULL)return true;
    if (a==NULL) return false;
    
    
    if(a->dato == l->dato){
        return esPrefijo(a->ph,l->sig);
        //como coincidieron, avanzo en hijos
    } else{
        return esPrefijo(a->sh,l);
        //no coincicieron, entonces lista sigue donde esta,y voy a los hermanos
    }
}

NodoLista* caminoAG(NodoAG *arbolGeneral, int dato) { //obligatorio
    
    if(arbolGeneral==NULL) return NULL;
    
    if(arbolGeneral->dato == dato){
        NodoLista* nuevo= new NodoLista(dato);
        return nuevo;
    }
    NodoLista* caminoHijo = caminoAG(arbolGeneral->ph, dato);
    if (caminoHijo != NULL) { //como el segundo caso base va a agregar el dato por la llamada recursiva anterior, si ya lo encontre, empiezo a agregar los nodos hasta ese num
        NodoLista* nuevo = new NodoLista(arbolGeneral->dato);
        nuevo->sig = caminoHijo;
        return nuevo;
    }
    //si no lo encontre en hijo, busco en hermano
    return caminoAG(arbolGeneral->sh, dato);
}

//Funcion Auxiliar
//Pre: Recibe un arbol, el nivel que quiero contar y el que estoy parado
//Pos: Devuelve la cantidad de nodos que hay en ese nivel
int contarNodosPorNivelAG(NodoAG* a, int nivel, int nivelActual) {
    if (a == NULL) return 0; //no sumo
    int suma=0;
    if (nivelActual == nivel) suma=1; //sumo 1
    
    return suma + contarNodosPorNivelAG(a->sh,nivel,nivelActual) + contarNodosPorNivelAG(a->ph,nivel,nivelActual+1);
    
}

int nivelConMasNodosAG(NodoAG * arbolGeneral) { //obligatorio
    if (arbolGeneral == NULL) return 0;
    
    int maximo = 0;
    int mejorNivel = 0;
    int altura = alturaAG(arbolGeneral);
   
    for (int nivel= 1;nivel<= altura ;nivel++) {
        //se puede hacer desde 1 porque ya se verifico que not null,entonces por lo menos tiene un nodo
        int cant = contarNodosPorNivelAG(arbolGeneral, nivel, 1);
        if (cant > maximo) {
            maximo = cant;
            mejorNivel = nivel;
        }
    }
        
        return mejorNivel;
}

