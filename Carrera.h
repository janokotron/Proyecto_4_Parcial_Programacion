#ifndef PROYECTO_4_PARCIAL_PROGRAMACION_CARRERA_H
#define PROYECTO_4_PARCIAL_PROGRAMACION_CARRERA_H
#include "Auto.h"
#include <vector>
#include <random>

class Carrera {
private:
    std::vector<Auto> catalogo;
    Auto autoJugador;
    Auto autoCPU;
    int distanciaMeta;
    int turnoActual;
    std::mt19937 rng;
    bool hayGanador() const;
    void inicializarCatalogo();
    void ejecutarTurno();
    void evaluarEvento(Auto& vehiculo, const string& etiqueta);
    void mostrarResultadoFinal() const;
    void esperarEspacio() const;


public:
    Carrera(int distanciaMeta = 1000);

    void seleccionarAutos();
    void iniciar();

};


#endif //PROYECTO_4_PARCIAL_PROGRAMACION_CARRERA_H
