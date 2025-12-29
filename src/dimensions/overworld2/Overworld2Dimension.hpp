#pragma once

#include <memory>
#include <mc/src-vanilla/vanilla_shared/common/world/level/dimension/OverworldDimension.hpp>
#include <mc/src/common/world/level/dimension/DimensionHeightRange.hpp>
#include <mc/src/common/world/level/dimension/DimensionBrightnessRamp.hpp>
#include <mc/src-deps/core/math/Color.hpp>

class ILevel;
class Scheduler;

class Overworld2Dimension : public OverworldDimension {
public:
    Overworld2Dimension(ILevel& level, DimensionType dimId, DimensionHeightRange heightRange, Scheduler& callbackContext, std::string dimensionName)
        : OverworldDimension(level, dimId, heightRange, callbackContext, dimensionName) {
        mHasWeather = true;
        mDefaultBrightness.sky = Brightness::MAX;
        mSeaLevel = 63;
        mDimensionBrightnessRamp = std::make_unique<DimensionBrightnessRamp>();
        mDimensionBrightnessRamp->buildBrightnessRamp();
    }

    virtual mce::Color getBrightnessDependentFogColor(const mce::Color& baseColor, float brightness) const override {

        float temp  = ((brightness * 0.94f) + 0.059999999f) * 1.0828f;
        float temp2 = ((brightness * 0.94f) + 0.059999999f) * 0.6504f;
	float temp3 = ((brightness * 0.91000003f) + 0.090000004f) * 0.9647f;

        auto result = baseColor;
        result.r    = baseColor.r * temp;
        result.g    = baseColor.g * temp2;
        result.b    = baseColor.b * temp3;

        return result;
    }
};