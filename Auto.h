#ifndef PROYECTO_4_PARCIAL_PROGRAMACION_AUTO_H
#define PROYECTO_4_PARCIAL_PROGRAMACION_AUTO_H

#include <iostream>
using namespace std;

class Auto {
private:
    string nombre;
    string marca;
    string modelo;
    int anio;
    int velocidadMaxima;     //m por turno
    int factorSuerte;        //escala del 1 al 10 (mientras mejor coche mejor)
    int posicionActual;  //m recorridos (no se pueden negativos y inicia en 0)
    int modificadorSiguienteTurno;  //m extra o penalizacion (factor suerte)

public:
    Auto (string nombre, string marca, string modelo, int anio, int velocidadMaxima, int factorSuerte):
        nombre(nombre),
        marca(marca),
        modelo(modelo),
        anio(anio),
        velocidadMaxima(velocidadMaxima),
        factorSuerte(factorSuerte),
        posicionActual(0),
        modificadorSiguienteTurno(0){
    }

    int avanzar (int tiradaSuerte);
    void aplicarBoost (int metrosExtra);
    void aplicarRetroceso (int metrosMenos);
    void reiniciar();
    void mostrarFicha() const;

    string getNombre() const;
    int getPosicionActual() const;
    int getVelocidadMaxima() const;
    int getFactorSuerte() const;



};


#endif //PROYECTO_4_PARCIAL_PROGRAMACION_AUTO_H
