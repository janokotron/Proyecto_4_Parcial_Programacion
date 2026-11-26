#include "Carrera.h"
#include <conio.h>

Carrera::Carrera(int distanciaMeta)
    : autoJugador("Base", "Generico", "Modelo", 2020, 20, 5),
      autoCPU("Base", "Generico", "Modelo", 2020, 20, 5),
      distanciaMeta(distanciaMeta),
      turnoActual(1),
      rng(std::random_device{}()) {
    inicializarCatalogo();
}

void Carrera::esperarEspacio() const {
    cout << "Presiona [ESPACIO] para el siguiente turno..." << endl;
    while (_getch() != ' ') {
    }
}

void Carrera::inicializarCatalogo() {
    catalogo.clear();
    catalogo.emplace_back("Lancer Evolution X", "Mitsubishi", "Lancer Evolution", 2015, 24, 5);
    catalogo.emplace_back("Ford GT", "Ford", "GT", 2022, 35, 0);
    catalogo.emplace_back("Ferrari 458 Italia", "Ferrari", "458 Italia", 2015, 33, 1);
    catalogo.emplace_back("Dugati Panigale V4", "Ducati", "Panigale V4", 2025, 30,2);
    catalogo.emplace_back("Yamaha YZ250", "Yamaha", "YZ250", 2025, 11, 10);
    catalogo.emplace_back("RAM 1500 TRX", "RAM", "1500 TRX", 2020, 19, 8);
}

void Carrera::seleccionarAutos() {
    cout << "\n==== CATALOGO DE VEHICULOS (META: " << distanciaMeta << "m) ====" << endl;
    for (int i = 0; i < catalogo.size(); i++) {
        cout << (i+1) << ". ";
        catalogo[i].mostrarFicha();
    }
    int eleccion = 0;
    do {
        cout << "Seleccione su vehiculo (1-" << catalogo.size() << "): \n";
        cin >> eleccion;
    }while (eleccion < 1 || eleccion > catalogo.size());

    autoJugador = catalogo[eleccion-1];
    autoJugador.reiniciar();

    uniform_int_distribution<size_t> distAuto(0, catalogo.size()-1);
    size_t idxCpu = distAuto(rng);
    autoCPU = catalogo[idxCpu];
    autoCPU.reiniciar();

    cout << "Tu auto: " << autoJugador.getNombre() << endl;
    cout << "Auto CPU: " << autoCPU.getNombre() << endl;
}

void Carrera::iniciar() {
    seleccionarAutos();
    turnoActual = 1;

    while (!hayGanador()) {
        if (turnoActual >= 1) {
            esperarEspacio();
        }
        ejecutarTurno();
        ++turnoActual;

    }
    mostrarResultadoFinal();
}

void Carrera::ejecutarTurno() {
    uniform_int_distribution<int> distSuerte(1,10);
    int suerteJugador = distSuerte(rng);
    int suerteCPU = distSuerte(rng);

    if (turnoActual > 1) {
        evaluarEvento(autoJugador, "Jugador 1");
        evaluarEvento(autoCPU, "CPU");
    }
    
    int avanceJugador = autoJugador.avanzar(suerteJugador);
    int avanceCPU = autoCPU.avanzar(suerteCPU);

    cout << "\n ----- Turno actual: " << turnoActual << "-----" << endl;
    cout << " Usted: " << autoJugador.getNombre() << " avanzo " << avanceJugador << "m" << endl;
    cout << "(Total : " << autoJugador.getPosicionActual() << " /" << distanciaMeta << " m)" << endl;
    cout << "CPU: " << autoCPU.getNombre() << " avanzo " << avanceCPU << "m" << endl;
    cout << "(Total : " << autoCPU.getPosicionActual() << " /" << distanciaMeta << " m)" << endl;

}

void Carrera::evaluarEvento(Auto& vehiculo, const string& etiqueta) {
    uniform_int_distribution<int> distProb(1, 100);
    uniform_int_distribution<int> distMetros(10, 30);
    int prob = distProb(rng);
    if (prob <= 20) {
        int extra = distMetros(rng);
        vehiculo.aplicarBoost(extra);
        cout << " --BOOST-- [" << etiqueta << "] " << vehiculo.getNombre() << " consiguio " << extra << " m extra" << endl;
    }else if (prob <=40) {
        int menos = distMetros(rng);
        vehiculo.aplicarRetroceso(menos);
        cout << " --Retrocesoooooo-- [" << etiqueta << "] "  << vehiculo.getNombre() << " se resbalo y perdio " << menos << " m" << endl;
    }

}

bool Carrera::hayGanador() const {
    return autoJugador.getPosicionActual() >= distanciaMeta || autoCPU.getPosicionActual() >= distanciaMeta;
}

void Carrera::mostrarResultadoFinal()const {
    int posJugador = autoJugador.getPosicionActual();
    int posCPU = autoCPU.getPosicionActual();
    cout << "\n==== RESULTADO FINAL (META: " << distanciaMeta << " m) ====" << endl;
    cout << "Jugador (" << autoJugador.getNombre() << "): " << posJugador << " m" << endl;
    cout << "CPU     (" << autoCPU.getNombre() << "): " << posCPU << " m" << endl;

    if (posJugador >= distanciaMeta && posCPU >= distanciaMeta) {
        if (posJugador > posCPU) {
            cout << "FELICIDADEEES USTED HA GANADOO!!!" << endl;
        } else if (posCPU > posJugador) {
            cout << "Usted ha Perdido, intente de nuevo" << endl;
        }else {
            cout << "Empateee" << endl;
        }
    }else if (posJugador >= distanciaMeta) {
        cout << "FELICIDADEEES USTED HA GANADOO!!!" << endl;
    }else if (posCPU >= distanciaMeta) {
        cout << "Usted ha Perdido, intente de nuevo" << endl;
    }
}