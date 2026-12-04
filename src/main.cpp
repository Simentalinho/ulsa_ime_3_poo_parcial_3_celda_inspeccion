#include <iostream>

#include "Bascula.h"
#include "CalibradorLaser.h"
#include "CamaraVision.h"
#include "SensorTemperatura.h"

#include "CatalogoPrototipos.h"

#include "ReglaPesoNormal.h"
#include "RangoTemperaturaNormal.h"

#include "CeldaInspeccion.h"
#include "DatosTurno.h"
#include "ReporteTurno.h"

using namespace calidad;

int main() {

    ReglaPesoNormal reglaPeso;

    RangoTemperaturaNormal reglaTemp;

    Bascula prototipoBascula(
        "B-01",
        &reglaPeso
    );

    CalibradorLaser prototipoLaser(
        "L-01"
    );

    CamaraVision prototipoCamara(
        "V-01"
    );

    SensorTemperatura prototipoSensor(
        "T-01",
        &reglaTemp
    );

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

    celda.iniciarTurno();

    for (const Pieza& pieza :
         piezasDelTurno())
    {
        celda.procesar(
            pieza
        );
    }

    std::cout << '\n';

    std::cout
        << celda.reporte();

    ReporteTurno esperado(
        12,
        6,
        {
            {"B-01", 2},
            {"L-01", 2},
            {"T-01",