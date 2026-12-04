#include "RangoTemperaturaNormal.h"

namespace calidad {

bool RangoTemperaturaNormal::acepta(
    double temperatura
) const {

    return temperatura >= 20.0 &&
           temperatura <= 35.0;
}

} // namespace calidad