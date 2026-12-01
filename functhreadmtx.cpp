#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

void contarPares(int* ini, int* fin, int& total_pares, mutex& mtx) {
    int sumpar=0;
    while(ini<fin){
    if(*ini%2==0){
        sumpar++;
    }
    ini++;}
    mtx.lock();
    total_pares+=sumpar;
    mtx.unlock();
}

int main() {
    int n = 6;
    int arr[] = {3, 8, 5, 12, 7, 10};
    int total_pares = 0;
    mutex mtx;
    thread t1(contarPares,arr,arr+n/2,ref(total_pares),ref(mtx));
    thread t2(contarPares,arr+n/2,arr+n,ref(total_pares),ref(mtx));
    // <A Completar>: crea y une (join) dos hilos t1 y t2 para ambas mitades
    t1.join();
    t2.join();

    cout << "Total de pares: " << total_pares << endl; // Esperado: 3 (8, 12, 10)
    return 0;
}
