#include "CalibradorLaser.h"

namespace calidad {

// Constructor: establece el desfase inicial y recibe el objeto delegado.
CalibradorLaser::CalibradorLaser(const std::string& id, ReglaLongitud* regla)
    : Dispositivo(id),
      desfase_(-0.3),
      regla_(regla != nullptr ? regla : new ReglaLongitudNormal()) {
}

// Constructor de copia: realiza copia profunda clonando la regla delegada.
CalibradorLaser::CalibradorLaser(const CalibradorLaser& otro)
    : Dispositivo(otro),
      desfase_(otro.desfase_),
      regla_(otro.regla_ != nullptr ? otro.regla_->clonar() : nullptr) {
}

// Operador de asignación por copia (copia profunda segura).
CalibradorLaser& CalibradorLaser::operator=(const CalibradorLaser& otro) {
    if (this != &otro) {
        Dispositivo::operator=(otro);
        desfase_ = otro.desfase_;
        delete regla_;
        regla_ = (otro.regla_ != nullptr) ? otro.regla_->clonar() : nullptr;
    }
    return *this;
}

// Destructor: libera la regla delegada propia de esta instancia.
CalibradorLaser::~CalibradorLaser() {
    delete regla_;
}

// Cambia el colaborador en tiempo de ejecución evitando punteros nulos.
void CalibradorLaser::setRegla(ReglaLongitud* nuevaRegla) {
    if (nuevaRegla == nullptr) {
        return;
    }
    delete regla_;
    regla_ = nuevaRegla;
}

// Mide la pieza aplicando el desfase y delega la decisión a regla_.
bool CalibradorLaser::inspeccionar(const Pieza& pieza) const {
    const double largoMedido = pieza.largo() + desfase_;
    return regla_->evaluar(largoMedido);
}

// Devuelve la identificación descriptiva del dispositivo.
std::string CalibradorLaser::descripcion() const {
    return "Calibrador laser";
}

// Elimina el desfase para restablecer la medición.
bool CalibradorLaser::calibrar() {
    desfase_ = 0.0;
    return true;
}

// Prototipo: crea un clon independiente de sí mismo.
CalibradorLaser* CalibradorLaser::clonar() const {
    return new CalibradorLaser(*this);
}

}  // namespace calidad