#include <iostream>
#include <memory>
using namespace std;

class Evaluador {
public:
    bool operator()(int x) {
        return x > 6;
    }
};

// Versión original (a modificar por Smart Pointer + Function Object):
void find_match(const unique_ptr<int[]>& arreglo, int n, Evaluador& obj) {
    cout << "Valores: ";
    for (int* p = arreglo.get(); p < arreglo.get() + n; p++) {
        cout << *p << " ";
    }
    cout << endl;

    cout << "Match: ";
    for (int* p = arreglo.get(); p < arreglo.get() + n; p++) {
        if (obj(*p)) {
            cout << *p << ",";
        }
    }
    cout << endl;
}

int main() {
    
    int n = 5;
    unique_ptr<int[]>arreglo(new int[n]);
    int*p=arreglo.get();
    *(p+0)=2; *(p+1)=4; *(p+2)=6; *(p+3)=8; *(p+4)=10; 

    Evaluador ev;
    find_match(arreglo,n,ev);
    

    return 0;
}
