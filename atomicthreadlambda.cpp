#include <iostream>
#include <thread>
using namespace std;
#include  <atomic>

atomic<int> suma_total(0);

void sumar_rango(int* inicio, int* fin) {
    int suma_local = 0;
    for (int* p = inicio; p < fin; p++) {
        suma_local += *p;
    }
    suma_total += suma_local; // <-- ZONA CRÍTICA (proteger con mutex)
}

int main() {
    int datos[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    int n = 8;

    // Lanza 2 hilos: primera mitad [0..4) y segunda mitad [4..8)
    thread t1([](int* inicio,int* fin){int suma_local = 0;
    for (int* p = inicio; p < fin; p++) {
        suma_local += *p;
    }
    suma_total += suma_local;}, datos, datos + (n / 2));
    thread t2([](int* inicio,int* fin){int suma_local = 0;
    for (int* p = inicio; p < fin; p++) {
        suma_local += *p;
    }
    suma_total += suma_local;}, datos + (n / 2), datos + n);

    t1.join();
    t2.join();

    cout << "Suma total: " << suma_total << endl; // Debe imprimir: 360
    return 0;
}
