#include <iostream>
using namespace std;

// A Completar: Escribe class FilaInversaIterator aquí
class FilaInversaIterator{
    private:
    int* data;
    int rows;
    int cols;
    int*puntero;
    public:
    FilaInversaIterator(int* p,int r,int c,int* ptr){
        data=p;
        rows=r;
        cols=c;
        puntero=ptr;
    }
    int operator*(){
        return *puntero;
    }
    bool operator!=(const FilaInversaIterator& other) const{
        return puntero!=other.puntero;
    }
    FilaInversaIterator& operator++(){
        puntero=puntero-1;
        return *this;
    }
    
};


class Matriz3x3 {
private:
    int rows = 3;
    int cols = 3;
    int data[9] = {1, 2, 3,
                   4, 5, 6,
                   7, 8, 9};
public:
    typedef FilaInversaIterator iterator;

    iterator begin() {
        return iterator(data, rows, cols, data + cols - 1); // Empieza en el 3
    }

    iterator end() {
        return iterator(data, rows, cols, data - 1);        // Termina antes del 1
    }
};

int main() {
    Matriz3x3 m;
    Matriz3x3::iterator it = m.begin();
    while (it != m.end()) {
        cout << *it << " "; // Debe imprimir: 3 2 1
        ++it;
    }
    return 0;
}
