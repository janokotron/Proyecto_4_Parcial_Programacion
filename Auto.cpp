#include "Auto.h"

int Auto::avanzar(int tiradaSuerte) {
    int bonoSuerte =(tiradaSuerte * factorSuerte)/5;

    int avance = velocidadMaxima + bonoSuerte + modificadorSiguienteTurno;
    if (avance < 0) {
        avance = 0;
    }

    posicionActual += avance;
    modificadorSiguienteTurno = 0;
    return avance;
}

void Auto::aplicarBoost (int metrosExtra) {
    if (metrosExtra > 0) {
        posicionActual += metrosExtra;
    }
}

void Auto::aplicarRetroceso (int metrosMenos) {
    if (metrosMenos > 0) {
        posicionActual -= metrosMenos;
        if (posicionActual < 0) {
            posicionActual = 0;
        }
    }
}

void Auto::reiniciar() {
    posicionActual = 0;
    modificadorSiguienteTurno = 0;
}

void Auto::mostrarFicha() const {
    cout << nombre << " | " << marca << " " << modelo << " (" << anio << ")" << " | Vel. max " << velocidadMaxima << " m/turno" << " | Suerte: " << factorSuerte << endl;
}

string Auto::getNombre() const {
    return nombre;
}

int Auto::getVelocidadMaxima() const {
    return velocidadMaxima;
}

int Auto::getFactorSuerte()const {
    return factorSuerte;
}

int Auto::getPosicionActual() const {
    return posicionActual;
}
