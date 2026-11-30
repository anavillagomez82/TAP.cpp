#include <iostream>
#include <memory>
using namespace std;

class Procesador {
public:
    inline void duplicar(int* arr, int tam) {
        for (int* p = arr; p < arr + tam; p++) {
            *p = (*p) * 2;
        }
    }

    inline void negar(int* arr, int tam) {
        for (int* p = arr; p < arr + tam; p++) {
            *p = -(*p);
        }
    }
};

int main() {
    Procesador proc;
    int n = 5;
    unique_ptr<int[]>arr(new int[n]);
    int*p=arr.get();
    *(p+0)=1;  *(p+1)=2;  *(p+2)=3;  *(p+3)=4;  *(p+4)=5;
    
    void(Procesador::*pm)(int*,int)=&Procesador::duplicar;
    (proc.*pm)(p,n);
    pm=&Procesador::negar;
    (proc.*pm)(p,n);

    for(int*a=p;a<p+n;a++){
        cout<<*a ;
    }
  return 0;
}
