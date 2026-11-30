#include <iostream>
#include <iterator>

const size_t ROWS_COUNT = 3;
const size_t COLS_COUNT = 4;

// <A Completar>
class StackMatrix;
class ColumnIterator {
    friend class StackMatrix;
    private:
    int* data;
    int rows;
    int cols;
    int* ptr;
    public:
    ColumnIterator (int* d,int r, int c, int*p){
        data=d;
        rows=r;
        cols=c;
        ptr=p;
    }
    void operator++(){
        ptr=ptr+cols;
    }
    bool operator!=(const ColumnIterator& other) const{
        return ptr!=other.ptr;
    }
    int& operator*()const{
        return *ptr;
    }
    ColumnIterator operator++(int){
        ColumnIterator temp=*this;
        ptr=ptr+cols;
        return temp;
    }
};

// 2. Clase StackMatrix Principal
class StackMatrix {
private:
    const int rows;
    const int cols;

    int data[ROWS_COUNT * COLS_COUNT];

public:
    typedef ColumnIterator iterator;

    StackMatrix() : rows(ROWS_COUNT), cols(COLS_COUNT) {
        int* ptr = data;
        size_t total_elements = rows * cols;
        int current_value = 1;

        for (size_t i = 0; i < total_elements; ++i) {
            *ptr = current_value++;
            ptr++;
        }
    }

    void print() {
        std::cout << "Matriz de enteros :" << std::endl;
        for (int* p = data; p < data + (rows * cols); p += cols) {
            for (int* q = p; q < p + cols; q++) {
                std::cout << *q << "\t";
            }
            std::cout << "\n";
        }
    }

    iterator begin() {
        return iterator(data, rows, cols, data);
    }

    iterator end() {
        return iterator(data, rows, cols, data + (rows * cols));
    }
};

int main() {
    StackMatrix mat;

    mat.print();

    std::cout << "\nRecorrido por COLUMNAS usando begin() y end():" << std::endl;

    StackMatrix::iterator it = mat.begin();
    StackMatrix::iterator en = mat.end();

    while (it != en) {
        std::cout << *it << " ";
        ++it;
    }

    std::cout << std::endl;

    return 0;
}
