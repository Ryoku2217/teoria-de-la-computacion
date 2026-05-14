#ifndef __SALIDA_HPP__
#define __SALIDA_HPP__

#include <iostream>
#include <string>
using namespace std;

class Salida {
    public:

        void mostrarEstado(const string& estado) {
            cout << "\n========== " << estado << " ========== " << endl;
        }

        void mostrarMensaje(const string& mensaje) {
            cout << mensaje << endl;
        }
        
        void mostrarTransicion(const string& transicion) {
            cout << ">> " << transicion << " <<" << endl;
        }
};

#endif // __SALIDA_HPP__