#ifndef __ENTRADA_HPP__
#define __ENTRADA_HPP__

#include <iostream>
#include <conio.h>
using namespace std;

class Entrada {
    public:

        bool hayComando(char& comando) {
            if(_kbhit()) {
                comando = tolower(_getch());
                return true;
            }
            return false;
        }
};

#endif // __ENTRADA_HPP__