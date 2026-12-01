#include <iostream>
#include <thread>
#include <functional>
using namespace std;

// Función libre dada: ordena [ini, fin) de menor a mayor usando solo punteros (sin [])
void ordenarRango(int* ini, int* fin) {
    for (int* i = ini; i < fin; i++) {
        for (int* j = i + 1; j < fin; j++) {
            if (*j < *i) {
                int temp = *i;
                *i = *j;
                *j = temp;
            }
        }
    }
}

// 1. Functor: ordena [ini, fin) usando punteros (sin [])
struct OrdenarFunctor {
    // <A Completar>
    void operator()(int*ini,int*fin){
        for (int* i = ini; i < fin; i++) {
        for (int* j = i + 1; j < fin; j++) {
            if (*j < *i) {
                int temp = *i;
                *i = *j;
                *j = temp;
            }
        }
    }
    }
};

// 2. Polimorfismo: clase base y derivada
struct EstrategiaOrden {
    virtual void ordenar(int* ini, int* fin) = 0;
    virtual ~EstrategiaOrden() = default;
};

struct OrdenPolimorfico : EstrategiaOrden {
    void ordenar(int*ini,int*fin)override{
        for (int* i = ini; i < fin; i++) {
        for (int* j = i + 1; j < fin; j++) {
            if (*j < *i) {
                int temp = *i;
                *i = *j;
                *j = temp;
            }
        }
    }
    }
};

int main() {
    int n = 16;
    int arr[] = {38, 12, 95, 4,  71, 23, 8, 60,  44, 19, 82, 3,  50, 15, 90, 27};
    OrdenarFunctor of;
    EstrategiaOrden* eo=new OrdenPolimorfico();
    auto lmb=[](int*ini,int*fin){for (int* i = ini; i < fin; i++) {
        for (int* j = i + 1; j < fin; j++) {
            if (*j < *i) {
                int temp = *i;
                *i = *j;
                *j = temp;
            }
        }
    }};
    auto lmbPoli = [](EstrategiaOrden* op, int* ini, int* fin) {
    op->ordenar(ini, fin);
};
    thread t1(ordenarRango,arr, arr + n/4);
    thread t2(of,arr+n/4,arr+n/2);
    thread t3(lmbPoli,eo,arr+n/2,arr+12);
    thread t4(lmb,arr+12,arr+n);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    // <A Completar>: imprime los 16 elementos usando punteros (sin []) y libera memoria dinámica
    ordenarRango(arr,arr+n);
    for(int*p=arr;p<arr+n;p++)
    cout<<*p<<" ";

    return 0;
}
