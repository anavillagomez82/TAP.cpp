#include <iostream>
#include <memory>
#include <thread>
#include <mutex>
#include <functional>
using namespace std;

int main() {
    int n = 8;
    unique_ptr<int[]> arr(new int[n]);

    // Llenado usando punteros (sin [])
    int* p = arr.get();
    *(p + 0) = 4;  *(p + 1) = 15; *(p + 2) = 8;  *(p + 3) = 21;
    *(p + 4) = 6;  *(p + 5) = 13; *(p + 6) = 2;  *(p + 7) = 19;

    int suma_menores_10 = 0;
    mutex mtx;

    // <A Completar>: define la lambda, crea t1 y t2 para ambas mitades y haz join()
    auto ul=[&](int*ini,int*fin){
        int sumamentem=0; 
        while(ini<fin){
            if(*ini<10){
                sumamentem+=*ini;
            }
            ini++;}
            mtx.lock();
            suma_menores_10+=sumamentem;
            mtx.unlock();
    };
    thread t1(ul,p,p+n/2);
    thread t2(ul,p+n/2,p+n);
    t1.join();
    t2.join();

    cout << "Suma de menores a 10: " << suma_menores_10 << endl; // Esperado: 20 (4 + 8 + 6 + 2)
    return 0;
}
