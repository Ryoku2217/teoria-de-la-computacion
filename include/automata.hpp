#ifndef __AUTOMATA_HPP__
#define __AUTOMATA_HPP__

#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>

using namespace std;
using namespace chrono;

enum Estado {
    Q0_Desconectado,
    Q1_Carga_Inicial,
    Q2_Carga_Segura,
    Q3_Primera_Interrupcion_Detectada,
    Q4_Carga_Despues_De_Primera_Interrupcion,
    Q5_Segunda_Interrupcion_Detectada,
    Q6_Carga_Despues_De_Segunda_Interrupcion,
    Q7_Patron_Ineficiente_Detectado,
    Q8_Patron_Eficiente
};

class Automata {
    
    private:
        atomic<Estado> estadoActual;
        void temporizador() {
            for (int i = 0; i < 15; i++) {
                if (estadoActual != Q1_Carga_Inicial and estadoActual != Q4_Carga_Despues_De_Primera_Interrupcion and estadoActual != Q6_Carga_Despues_De_Segunda_Interrupcion) {
                    return;
                }
                this_thread::sleep_for(seconds(1));
                if (estadoActual != Q1_Carga_Inicial and estadoActual != Q4_Carga_Despues_De_Primera_Interrupcion and estadoActual != Q6_Carga_Despues_De_Segunda_Interrupcion) {
                    return;
                }
                cout << "\n========== Tiempo transcurrido: " << i + 1 << " ========== " << endl;
            }
            if (estadoActual == Q1_Carga_Inicial or estadoActual == Q4_Carga_Despues_De_Primera_Interrupcion or estadoActual == Q6_Carga_Despues_De_Segunda_Interrupcion) {
                estadoActual = Q2_Carga_Segura;
            }
            
        }
    public:
        Automata() {
            estadoActual = Q0_Desconectado;
        }
        ~Automata() { }
        
        Estado getEstado() const {
            return estadoActual;
        }

        void conectar() {
            if(estadoActual == Q0_Desconectado) {
                estadoActual = Q1_Carga_Inicial;
            } else if (estadoActual == Q3_Primera_Interrupcion_Detectada) {
                estadoActual = Q4_Carga_Despues_De_Primera_Interrupcion;
            } else if (estadoActual == Q5_Segunda_Interrupcion_Detectada) {
                estadoActual = Q6_Carga_Despues_De_Segunda_Interrupcion;
            }
        }

        void desconectarRapido() {
            if(estadoActual == Q1_Carga_Inicial) {
                estadoActual = Q3_Primera_Interrupcion_Detectada;
            } else if (estadoActual == Q4_Carga_Despues_De_Primera_Interrupcion) {
                estadoActual = Q5_Segunda_Interrupcion_Detectada;
            } else if (estadoActual == Q6_Carga_Despues_De_Segunda_Interrupcion) {
                estadoActual = Q7_Patron_Ineficiente_Detectado;
            }
        }

        void desconectarSeguro() {
            if(estadoActual == Q2_Carga_Segura){
                estadoActual = Q8_Patron_Eficiente;
            }
        }

        void iniciarTemporizador() {
            thread hilo(&Automata::temporizador, this);
            hilo.detach();
        }

};

#endif // __AUTOMATA_HPP__