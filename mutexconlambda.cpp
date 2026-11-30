#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

void contar_pares(int* inicio, int* fin, int id_hilo, int& total_pares) {
    int locales = 0;
    for (int* p = inicio; p < fin; p++) {
        if (*p % 2 == 0) {
            locales++;
        }
    }
    // <-- ZONA CRÍTICA (proteger total_pares y cout con mutex)
    total_pares += locales;
    cout << "Hilo " << id_hilo << " encontro: " << locales << endl;
}

int main() {
    int datos[10] = {3, 8, 12, 5, 7, 14, 20, 9, 2, 11};
    int n = 10;
    int total_pares=0;
    mutex mtx;
    auto lamb=[&total_pares,&mtx](int* inicio, int* fin, int id_hilo){int locales = 0;
    for (int* p = inicio; p < fin; p++) {
        if (*p % 2 == 0) {
            locales++;
        }
    }
    mtx.lock();
    total_pares += locales;
    cout << "Hilo " << id_hilo << " encontro: " << locales << endl;
    mtx.unlock();
};
    thread t1(lamb, datos, datos + 5, 1);
    thread t2(lamb, datos + 5, datos + n, 2);

    t1.join();
    t2.join();

    cout << "Total de pares: " << total_pares << endl; // Debe imprimir: 5
    return 0;
}
