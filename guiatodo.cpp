#include <iostream>
#include <thread>
#include <mutex>
#include <functional>
using namespace std;

// 1. FUNCTOR: struct/clase con operator()
struct Functor {
    int factor;
    Functor(int f) : factor(f) {}
    int operator()(int x) const {
        return x * factor;
    }
};

// 2. PUNTERO A METODO: clase con metodo miembro
struct Calculadora {
    int base = 10;
    int sumarBase(int x) {
        return base + x;
    }
};

// 3. PUNTERO A FUNCION: funcion libre
int sumarDos(int a, int b) {
    return a + b;
}

// 5. POLIMORFISMO: clase base con metodo virtual y clase derivada
struct Operacion {
    virtual int ejecutar(int x) = 0;
    virtual ~Operacion() = default;
};

struct AlCuadrado : Operacion {
    int ejecutar(int x) override {
        return x * x;
    }
};

// Funcion auxiliar que demuestra llamadas en codigo normal
void demostrarEnFuncionNormal(
    Functor& fn,
    int (Calculadora::*pm)(int),
    Calculadora& calc,
    int (*pf)(int, int),
    const function<int(int)>& lmb,
    Operacion* op
) {
    cout << "--- En funcion normal ---" << endl;
    cout << "Functor: " << fn(5) << endl;
    cout << "Puntero a metodo: " << (calc.*pm)(5) << endl;
    cout << "Puntero a funcion: " << pf(3, 4) << endl;
    cout << "Lambda: " << lmb(6) << endl;
    cout << "Polimorfismo: " << op->ejecutar(5) << endl;
}

int main() {
    mutex mtx;

    // Inicializacion en main()
    Functor fn(2);
    int (Calculadora::*pm)(int) = &Calculadora::sumarBase;
    Calculadora calc;
    int (*pf)(int, int) = &sumarDos;

    // 4. LAMBDA: captura + parametros + cuerpo
    auto lmb = [](int x) {
        return x + 100;
    };

    Operacion* op = new AlCuadrado();

    // Llamada desde una funcion normal
    demostrarEnFuncionNormal(fn, pm, calc, pf, lmb, op);

    // Resultados compartidos para los hilos
    int r_fn = 0, r_pm = 0, r_pf = 0, r_lmb = 0, r_poli = 0;

    cout << "\n--- En std::thread ---" << endl;

    // 1. Functor en thread
    thread t1([&fn, &r_fn, &mtx](int val) {
        int res = fn(val);
        mtx.lock();
        r_fn = res;
        mtx.unlock();
    }, 5);

    // 2. Puntero a metodo en thread (puntero a metodo, &objeto, argumentos)
    thread t2([pm, &calc, &r_pm, &mtx](int val) {
        int res = (calc.*pm)(val);
        mtx.lock();
        r_pm = res;
        mtx.unlock();
    }, 5);

    // 3. Puntero a funcion en thread
    thread t3([pf, &r_pf, &mtx](int a, int b) {
        int res = pf(a, b);
        mtx.lock();
        r_pf = res;
        mtx.unlock();
    }, 3, 4);

    // 4. Lambda en thread
    thread t4([&lmb, &r_lmb, &mtx](int val) {
        int res = lmb(val);
        mtx.lock();
        r_lmb = res;
        mtx.unlock();
    }, 6);

    // 5. Polimorfismo en thread (puntero a clase base invocado dentro del hilo)
    thread t5([op, &r_poli, &mtx](int val) {
        int res = op->ejecutar(val);
        mtx.lock();
        r_poli = res;
        mtx.unlock();
    }, 5);

    // Esperar a todos los hilos antes de leer resultados y liberar memoria
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

    cout << "Functor (thread): " << r_fn << endl;
    cout << "Puntero a metodo (thread): " << r_pm << endl;
    cout << "Puntero a funcion (thread): " << r_pf << endl;
    cout << "Lambda (thread): " << r_lmb << endl;
    cout << "Polimorfismo (thread): " << r_poli << endl;

    delete op;
    return 0;
  /*
 * ============================================================================
 * GUIA RAPIDA: INVOCABLES Y POLIMORFISMO EN C++ (FUNCION NORMAL vs std::thread)
 * ============================================================================
 *
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Mecanismo          | Como se inicializa / define                  | Como se llama en funcion normal                | Como se llama en std::thread                       | Que se necesita en main() para que funcione              |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Functor            | struct Fn {                                  | Como funcion sobre el objeto:                  | Pasa objeto (o ref(fn) si muta estado) y args:     | Instanciar el objeto functor (Fn fn;) y hacer join()     |
 * |                    |   int operator()(int x) { return x * 2; }  | int r = fn(5);                                 | thread t(fn, 5);                                   | antes de leer atributos modificados.                     |
 * |                    | };                                           |                                                |                                                    |                                                          |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Puntero a metodo   | int (Clase::*pm)(int) = &Clase::metodo;     | Con objeto: (obj.*pm)(5);                      | Pasa pm (o &Clase::metodo), &obj (o ref(obj)) y    | Tener objeto obj (o puntero ptr), puntero pm, y hacer    |
 * |                    |                                              | Con puntero: (ptr->*pm)(5);                    | args: thread t(pm, &obj, 5);                       | join() antes de leer resultados.                         |
 * |                    |                                              | (Parentesis obligatorios)                      |                                                    |                                                          |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Puntero a funcion  | int suma(int a, int b) { ... }               | Llamada directa por nombre o puntero:          | Pasa puntero/nombre de funcion y sus args:         | Tener definida la funcion libre y su puntero pf, y hacer |
 * |                    | int (*pf)(int, int) = &suma;                 | suma(2, 3);  o  pf(2, 3);                      | thread t(pf, 2, 3);                                | join().                                                  |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Lambda             | auto lmb = [&](int* a, int* b) {           | Como funcion normal:                           | Pasa la lambda y sus args:                         | Definir la lambda, cuidar capturas ([&] + mutex si hay   |
 * |                    |   ...                                        | lmb(ini, fin);                                 | thread t(lmb, ini, fin);                           | escritura compartida), y hacer join().                   |
 * |                    | };                                           |                                                |                                                    |                                                          |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 * | Polimorfismo       | Clase base con virtual ... = 0; + hija con   | A traves de puntero o referencia a la base:    | Pasa funcion/lambda que reciba Base* y llame a     | Crear objeto derivado asignado a puntero Base*, hacer    |
 * |                    | override. Base* b = new Hija();              | b->metodo(x);                                  | b->metodo(x): thread t(lmbPoli, b, x);             | join(), y liberar con delete b; (si uso new).            |
 * +--------------------+----------------------------------------------+------------------------------------------------+----------------------------------------------------+----------------------------------------------------------+
 */


}
}
