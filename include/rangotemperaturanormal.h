#pragma once

#include "ReglaTemperatura.h"

namespace calidad {

class RangoTemperaturaNormal
    : public ReglaTemperatura {

public:

    bool acepta(
        double temperatura
    ) const override;

    RangoTemperaturaNormal*
    clonar() const override;
};

}