#include "Carrera.h"

Carrera::Carrera(int distanciaMeta)
    : autoJugador("Base", "Generico", "Modelo", 2020, 20, 5),
      autoCPU("Base", "Generico", "Modelo", 2020, 20, 5),
      distanciaMeta(distanciaMeta),
      turnoActual(1),
      rng(std::random_device{}()) {
    inicializarCatalogo();
}

void Carrera::inicializarCatalogo() {
    catalogo.clear();
    catalogo.emplace_back("Lancer Evolution X", "Mitsubishi", "Lancer Evolution", 2015, 24, 5);
    catalogo.emplace_back("Ford GT", "Ford", "GT", 2022, 35, 2);
    catalogo.emplace_back("Ferrari 458 Italia", "Ferrari", "458 Italia", 2015, 33, 3);
    catalogo.emplace_back("Dugati Panigale V4", "Ducati", "Panigale V4", 2025, 30,4);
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
        cout << "Seleccione su vehiculo (1-" << catalogo.size() << "): ";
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