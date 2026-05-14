#include "entrada.hpp"
#include "salida.hpp"
#include "automata.hpp"

int main()
{
    Entrada entrada;
    Salida salida;
    Automata automata;

    char comando;
    bool activo = true;

    while (activo)
    {
        Estado estado = automata.getEstado();

        switch (estado)
        {
        case Q0_Desconectado:
            salida.mostrarEstado("q0: DESCONECTADO");
            salida.mostrarMensaje("Ingresar 'c' para conectar vehiculo:");
            while (automata.getEstado() == Q0_Desconectado)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'c')
                    {
                        automata.conectar();
                        salida.mostrarTransicion("Vehiculo conectado");
                    }
                }
            };
            break;
        case Q1_Carga_Inicial:
            salida.mostrarEstado("q1: Carga inicial");
            salida.mostrarMensaje("Espera 15 segundos...");
            salida.mostrarMensaje("Presiona 'd' para desconexion rapida");
            automata.iniciarTemporizador();
            while (automata.getEstado() == Q1_Carga_Inicial)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'd')
                    {
                        automata.desconectarRapido();
                        salida.mostrarMensaje("Desconexion rapida detectada");
                    }
                }
            };
            break;
        case Q2_Carga_Segura:
            salida.mostrarEstado("q2: Carga segura");
            salida.mostrarMensaje("Puedes desconectar sin riesgo");
            salida.mostrarMensaje("Presiona 'd' para desconexion");
            while (automata.getEstado() == Q2_Carga_Segura)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'd')
                    {
                        automata.desconectarSeguro();
                        salida.mostrarTransicion("Patron eficiente sin riesgo");
                    }
                }
            };
            break;
        case Q3_Primera_Interrupcion_Detectada:
            salida.mostrarEstado("q3: Primera interrupcion detectada");
            salida.mostrarMensaje("Ingresa 'c'para reconectar");
            while (automata.getEstado() == Q3_Primera_Interrupcion_Detectada)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'c')
                    {
                        automata.conectar();
                    }
                }
            }
            break;
        case Q4_Carga_Despues_De_Primera_Interrupcion:

            salida.mostrarEstado("q4: Carga despues de primera interrupcion");
            salida.mostrarMensaje("Esperando 15 segundos...");
            salida.mostrarMensaje("Presiona 'd' para desconexion rapida");
            automata.iniciarTemporizador();
            while (automata.getEstado() == Q4_Carga_Despues_De_Primera_Interrupcion)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'd')
                    {
                        automata.desconectarRapido();
                        salida.mostrarMensaje("Desconexion rapida detectada");
                    }
                }
            }
            break;
        case Q5_Segunda_Interrupcion_Detectada:
            salida.mostrarEstado("q5: Segunda interrupcion detectada");
            salida.mostrarMensaje("Ingresa 'c'para reconectar");
            while (automata.getEstado() == Q5_Segunda_Interrupcion_Detectada)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'c')
                    {
                        automata.conectar();
                    }
                }
            }
            break;
        case Q6_Carga_Despues_De_Segunda_Interrupcion:
            salida.mostrarEstado("q6: Carga despues de segunda interrupcion");
            salida.mostrarMensaje("Esperando 15 segundos...");
            salida.mostrarMensaje("Presiona 'd' para desconexion rapida");
            automata.iniciarTemporizador();
            while (automata.getEstado() == Q6_Carga_Despues_De_Segunda_Interrupcion)
            {
                if (entrada.hayComando(comando))
                {
                    if (comando == 'd')
                    {
                        automata.desconectarRapido();
                        salida.mostrarMensaje("Desconexion rapida detectada");
                    }
                }
            }
            break;
        case Q7_Patron_Ineficiente_Detectado:
            salida.mostrarEstado("q7: Patron ineficiente detectado");
            salida.mostrarMensaje("Demasiadas desconexiones rapidas");
            activo = false;
            break;
        case Q8_Patron_Eficiente:
            salida.mostrarEstado("q8: Patron eficiente");
            salida.mostrarMensaje("La carga se realizo correctamente");
            salida.mostrarMensaje("No se detectaron desconexiones peligrosas");
            activo = false;
            break;
        }
    }
    cout << "\nFin de la simulacion del automata." << endl;
    system("pause");
    return 0;
}
