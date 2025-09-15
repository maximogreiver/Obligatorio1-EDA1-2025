#include "EjerciciosComienzo.h"



int suma(int a, int b) { //opcionsl
    int s = a + b;
    return s;
}

void tablaDel(unsigned int tablaDel, unsigned int desde, unsigned int hasta) { //opcionsl
    int cuenta;
    for(int i=desde; i<=hasta; i++){
        cuenta= tablaDel*i;
        cout << i <<"*"<< tablaDel<<"="<< cuenta;
        if (i<hasta){
            cout<<";";
        }
    }
}


//Funcion Auxiliar
//Pre: Recibe dos variables y halla el maximo comun divisor entre ellos a traves del metodo de Euclides
//Pos: Devuelve el maximo comun divisor entre ambas variables.
int mcd(int a, int b) {
    while (b != 0) {
        int aux = b;
        b = a % b;
        a = aux;
    }
    return a;
}

void simplificar(int n, int d) {  //opcional
    if (n==0){
        cout<<" "<<n<<"/"<<d;
    } else{
        int divisor = mcd(n, d);
        n= n/divisor;
        d= d/divisor;
        cout<< n << "/" << d;
    }
}


int ocurrencias123Repetidos(int* vector, int largo) { //obligatorio
    int cant = 0;
    int i=0;
    bool encontre1=false;
    bool encontre2=false;
    bool encontre3=false;
    while (i<largo){
        encontre1=false;
        encontre2=false;
        encontre3=false;
        if (vector[i]==1){
            encontre1=true;
            i++;
            
            while (i < largo && vector[i] == 1) {
                i++;
            }
            
            if ( i<largo && vector[i]==2 && encontre1 ){
                encontre2 = true;
                i++;
                
                while (i < largo && vector[i] == 2) {
                    i++;
                }
                
                if ( i<largo && vector[i]==3 && encontre2 ){
                    encontre3=true;
                    i++;
                }
            }
        }
        if (encontre1 && encontre2 && encontre3){
            cant++;
        } else{
            i++;
        }
    }
    return cant;
}

int maximoNumero(unsigned int n) { //obligatorio
    int* lista= new int[n];
    int max= INT_MIN;
    for (int i=0; i<n; i++) {
        cin >> lista[i];
        if (lista[i]> max) {
            max = lista[i];
        }
    }
    return max;
}

void ordenarVecInt(int *vec, int largoVec) { //obligatorio
    for (int i = 0; i < largoVec - 1; i++) {
            int posMin = i;

            for (int j = i + 1; j < largoVec; j++) {
                if (vec[j] < vec[posMin]) {
                    posMin = j;
                }
            }
            if (posMin != i) {
                int aux = vec[i];
                vec[i] = vec[posMin];
                vec[posMin] = aux;
            }
        }
}

int* intercalarVector(int* v1, int* v2, int l1, int l2){ //obligatorio
    if (l1 == 0 && l2 == 0) {
        return NULL;
    }
    int* juntos= new int[l1+l2];
    int i=0;
    int j=0;
    int posJuntos=0;
    while (i<l1 && j<l2){
        if( v1[i] < v2[j]){
            juntos[posJuntos]= v1[i];
            i++;
            posJuntos++;
        } else {
            juntos[posJuntos]= v2[j];
            j++;
            posJuntos++;
        }
    }
    while (i<l1){
        juntos[posJuntos]= v1[i];
        i++;
        posJuntos++;
    }
    while (j<l2){
        juntos[posJuntos]= v2[j];
        j++;
        posJuntos++;
    }
	return juntos;
}

bool subconjuntoVector(int* v1, int* v2, int l1, int l2){ //obligatorio
    bool resp= true;
    bool* aux= new bool[l1];
    for(int i=0;i<l1;i++){
        for(int j=0;j<l2;j++){
            if ( v1[i]==v2[j] ) {
                aux[i]=true;
            }
        }
    }
    for (int i=0;i<l1 && resp;i++){
        if (!aux[i]){
            resp=false;
        }
    }
        
	return resp;
}
//Funcion Auxiliar
//Pre: Recibe un char
//Pos: Si es minuscula, convierte a maysucula y al reves. En otro caso lo devuelve tal y cual estaba
char conversorDeChars(char x){
    if (x >= 65 && x <=90){
        return x+32;
    }else if(x >= 97 && x <=122){
        return x-32;
    }
    return x;
}

char* invertirCase(char* str) { //obligatorio
    int largo = 0;
    while (str[largo] != '\0'){
        largo++;
    }
    
    char* resultado = new char[largo + 1];
    for(int i=0;i<largo;i++){
        char x= conversorDeChars(str[i]);
        resultado[i]=x;
    }
    resultado[largo] = '\0';  
    return resultado;
}



int islas(char** mapa, int col, int fil){ //opcionsl
	// IMPLEMENTAR SOLUCION
    return 0;
}

unsigned int ocurrenciasSubstring(char **vecStr, int largoVecStr, char *substr){ //opcional
	// IMPLEMENTAR SOLUCION
    return 0;
}

//Funcion Auxiliar
//Pre: Recibe un string
//Pos:Devuelve el largo del mismo
int largoString(char *string) {
    int largo = 0;
    while (string[largo] != '\0') {
        largo++;
    }
    return largo;
}

//Funcion Auxiliar
//Pre: Recibe dos string
//Pos: Copia el string y lo devuelve.
char *copiarString(char *nuevo, char *recibido) {
    int i = 0;
    while (recibido[i] != '\0') {
        nuevo[i] = recibido[i];
        i++;
    }
    nuevo[i] = '\0';
    return nuevo;
}

//Funcion Auxiliar
//Pre: Recibe dos strings
//Pos: Compara lexograficamente y devuelve cual va primero.
int compararString( char *str1,  char *str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] < str2[i]) {
            return -1;
        } else if (str1[i] > str2[i]) {
            return 1;
        }
        i++;
    }
    if (str1[i] == '\0' && str2[i] != '\0') return -1;
    if (str1[i] != '\0' && str2[i] == '\0') return 1;
    return 0;
}


char **ordenarVecStrings(char **vecStr, int largoVecStr) //obligatorio
{
    if (largoVecStr == 0) {
        return NULL;
    }
    char **nuevo = new char*[largoVecStr];
        
    for (int i = 0; i < largoVecStr; i++) {
        int len = largoString(vecStr[i]);
        //para no compartir memoria
        nuevo[i] = new char[len + 1];
        copiarString(nuevo[i], vecStr[i]);
    }
        
    //con bubble sort
    for (int i = 0; i < largoVecStr - 1; i++) {
        for (int j = 0; j < largoVecStr - i - 1; j++) {
    // comparo los strings de j y j+1
            if (compararString(nuevo[j], nuevo[j + 1]) > 0) {
                // swapeo si estan al reves
                char* aux= nuevo[j];
                nuevo[j]=nuevo[j+1];
                nuevo[j+1] = aux;
                }
            }
        }
        return nuevo;
}

char** splitStr(char* str, char separador, int &largoRet) //opcional
{
	// IMPLEMENTAR SOLUCION
	return NULL;
}

void ordenarVecIntMergeSort(int* vector, int largo) //opcional
{
	// IMPLEMENTAR SOLUCION
}
