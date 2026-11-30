#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
using namespace std;

void printArray(int arr[], int n)
{
    for (int* i = arr; i < arr + n; i++)
        cout << *i << " ";
    cout << endl;
}

// Función original (reemplázala por una lambda function en main)
int cuadrado(int* a) {
    return *a * *a;
}

// Driver method
int main()
{
    srand(time(NULL));
    int n = 6;
    int* arr = new int[n];
    for (int* p = arr; p < arr + n; p++){
        *p = rand() % 10;}
    auto lamb=[](int*a){return *a**a;};
    int m = 3;
    int* newarr = new int[m * n];
    for (int* p = arr + n - 1, *q = newarr + (m * n) - 1; p >= arr; p--)
    {
        *q = *p;
        q--;
        for (int r = 0; r < m - 1; r++)
        {
            
            *q = lamb(q+1);
            //cuadrado(q + 1);
            q--;
        }
    }

    cout << "Array Original: \n";
    printArray(arr, n);
    cout << "Array Final: \n";
    printArray(newarr, n * m);

    delete[] arr;
    delete[] newarr;
    return 0;
}
