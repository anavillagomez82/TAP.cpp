#include <iostream>
using namespace std;
#include <memory>

int triplicar(int* x) {
    return (*x) * 3;
}

int main() {
    int n = 4;

    unique_ptr<int[]>arr(new int[n]);

    for (int* p = arr.get(); p < arr.get() + n; p++) {
        *p = (p - arr.get()) + 1; // Llena con 1, 2, 3, 4
    }

    for (int* p = arr.get(); p < arr.get() + n; p++) {
        *p = [p](){return *p*3;}();
        
    }

    for (int* p = arr.get(); p < arr.get() + n; p++) {
        cout << *p << " "; // Debe imprimir: 3 6 9 12
    }

    return 0;
}
