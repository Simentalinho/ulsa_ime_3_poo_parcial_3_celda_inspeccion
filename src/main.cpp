#include <iostream>

#include "Bascula.h"
#include "CalibradorLaser.h"
#include "CamaraVision.h"
#include "SensorTemperatura.h"

#include "CatalogoPrototipos.h"

#include "ReglaTemperaturaNormal.h"

#include "CeldaInspeccion.h"
#include "DatosTurno.h"
#include "ReporteTurno.h"

using namespace calidad;

int main() {

    // PROTOTIPOS

    Bascula prototipoBascula("B-01");

    CalibradorLaser prototipoLaser(
        "L-01"
    );

    CamaraVision prototipoCamara(
        "V-01"
    );

    SensorTemperatura prototipoSensor(
        "T-01",
        new ReglaTemperaturaNormal()
    );

    // CATALOGO

    CatalogoPrototipos catalogo;

    catalogo.registrar(
        "bascula",
        &prototipoBascula
    );

    catalogo.registrar(
        "laser",
        &prototipoLaser
    );

    catalogo.registrar(
        "camara",
        &prototipoCamara
    );

    catalogo.registrar(
        "sensor",
        &prototipoSensor
    );

    // CELDA ARMADA CON CLONES

    CeldaInspeccion celda;

    celda.agregarDispositivo(
        catalogo.crear("bascula")
    );

    celda.agregarDispositivo(
        catalogo.crear("laser")
    );

    celda.agregarDispositivo(
        catalogo.crear("camara")
    );

    celda.agregarDispositivo(
        catalogo.crear("sensor")
    );

    // TURNO

    celda.iniciarTurno();

    for (
        const Pieza& pieza :
        piezasDelTurno()
    ) {
        celda.procesar(
            pieza
        );
    }

    std::cout << '\n';

    std::cout
        << celda.reporte();

    // REPORTE ESPERADO

    ReporteTurno esperado(
        12,
        6,
        {
            {"B-01", 2},
            {"L-01", 2},
            {"T-01", 2},
            {"V-01", 2}
        }
    );

    if (
        celda.reporte()
        ==
        esperado
    ) {
        std::cout
            << "\nReporte correcto\n";
    }
    else {

        std::cout
            << "\nReporte con diferencias\n";
    }

    return 0;
}