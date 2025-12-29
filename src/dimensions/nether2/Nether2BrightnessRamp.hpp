#pragma once
#include <mc/src/common/world/level/dimension/DimensionBrightnessRamp.hpp>

class Nether2BrightnessRamp : public DimensionBrightnessRamp {
public:
    virtual ~Nether2BrightnessRamp() = default;

    virtual float getBaseAmbientValue() override {
        return 0.1f;
    }
};
