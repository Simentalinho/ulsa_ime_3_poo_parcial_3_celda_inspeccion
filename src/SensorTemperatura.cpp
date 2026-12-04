#include "SensorTemperatura.h"

namespace calidad {

SensorTemperatura::SensorTemperatura(
    const std::string& id,
    ReglaTemperatura* regla
)
: Dispositivo(id),
  regla_(regla)
{
}

SensorTemperatura::SensorTemperatura(
    const SensorTemperatura& otro
)
: Dispositivo(otro),
  regla_(otro.regla_)
{
}

bool SensorTemperatura::inspeccionar(
    const Pieza& pieza
) const {

    if (regla_ == nullptr) {
        return false;
    }

    return regla_->acepta(
        pieza.temperatura()
    );
}

std::string SensorTemperatura::descripcion() const {

    return "Sensor temperatura";
}

SensorTemperatura*
SensorTemperatura::clonar() const {

    return new SensorTemperatura(*this);
}

}