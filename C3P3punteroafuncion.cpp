#include <iostream>
using namespace std;

// <A Completar>: Agrega template y el cuerpo de las 4 funciones del alfil
// Cada función debe calcular la nueva posición (a 1 celda en diagonal) e imprimir su valor
template<class T>
void alfilSuperiorIzquierda(T* pieza, int cols) {
    cout<<*(pieza-cols-1);
}
template<class T>
void alfilSuperiorDerecha(T* pieza, int cols) {
    cout<<*(pieza-cols+1);
}
template<class T>
void alfilInferiorIzquierda(T* pieza, int cols) {
    cout<<*(pieza+cols-1);
}
template<class T>
void alfilInferiorDerecha(T* pieza, int cols) {
    cout<<*(pieza+cols+1);
}

// <A Completar>: Agrega template, completa los parámetros para recibir el array
// de 4 punteros a función y recórrelo con punteros para ejecutar cada función
template<class T>
void movimiento(T* pieza, int cols, void(**p)(T*,int)) {
    cout << "Movimientos de un casillero:" << endl;
    for(void(**pi)(T*,int)=p;pi<p+4;pi++){
        (*pi)(pieza,cols);
    }
}

int main() {
    const int ROWS = 5;
    const int COLS = 6;
   
    int tablero[ROWS][COLS] = {{71, 72, 73, 80, 11, 12},
    {24, 25, 26, 13, 14, 15},
    {67, 68, 69, 16, 17, 18},
    {27, 28, 29, 36, 37, 38},
    {47, 48, 49, 56, 57, 58}};

    // Puntero apuntando al número 69 (fila 2, columna 2)
    int* pieza = *tablero + (2 * COLS) + 2;

    // <A Completar>: Declara el array con las 4 funciones de movimiento
    void(*pf[])(int*, int)={alfilSuperiorIzquierda<int>,alfilSuperiorDerecha<int>,alfilInferiorIzquierda<int>,alfilInferiorDerecha<int>};
    movimiento<int>(pieza,COLS,pf);
    

    return 0;
}
