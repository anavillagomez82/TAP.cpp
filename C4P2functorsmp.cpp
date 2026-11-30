#include <iostream>
#include <memory>
using namespace std;

struct Funcion {
    void operator()(const unique_ptr<char[]>& A, int tam) {
        char* q = A.get() + tam - 1;
        bool noinicial = false;
        for (char* p = A.get() + tam - 1; p >= A.get(); p--) {
            if (*p != ' ')
                noinicial = true;
            if (noinicial) {
                *q = *p;
                q--;
            }
        }
        for (char* p = q; p >= A.get(); p--) {
            *p = ' ';
        }
    }
};

int main() {
    int n = 11;
    Funcion f;
    unique_ptr<char[]>array(new char[n]);

    *(array.get() + 0) = 'C'; *(array.get() + 1) = '+'; *(array.get() + 2) = '+'; *(array.get() + 3) = ' ';
    *(array.get() + 4) = 'j'; *(array.get() + 5) = 'a'; *(array.get() + 6) = 'v'; *(array.get() + 7) = 'a';
    *(array.get() + 8) = ' '; *(array.get() + 9) = ' '; *(array.get() + 10) = ' ';

    for (int i = 0; i < n; i++)
        std::cout << array.get()[i];
    std::cout << "\n";


    f(array, n);

    for (int i = 0; i < n; i++)
        std::cout << array.get()[i];
    std::cout << "\n";


    return 0;
}
