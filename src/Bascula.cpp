#include "Bascula.h"

namespace calidad {

// Constructor de la báscula.
Bascula::Bascula(
    const std::string& id,
    ReglaPeso* regla
)
    : Dispositivo(id),
      desfase_(0.4),
      regla_(regla)
{
}

// Inspecciona el peso y delega la decisión a ReglaPeso.
bool Bascula::inspeccionar(const Pieza& pieza) const {

    if (regla_ == nullptr) {
        return false;
    }

    const double pesoMedido = pieza.peso() + desfase_;

    return regla_->acepta(pesoMedido);
}

// Devuelve la descripción del dispositivo.
std::string Bascula::descripcion() const {
    return "Bascula";
}

// Restablece el desfase mediante la calibración.
bool Bascula::calibrar() {
    desfase_ = 0.0;
    return true;
}

// Crea una copia de la báscula.
Bascula* Bascula::clonar() const {
    return new Bascula(*this);
}

}