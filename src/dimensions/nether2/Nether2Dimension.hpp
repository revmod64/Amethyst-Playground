#pragma once

#include <memory>
#include <mc/src-vanilla/vanilla_shared/common/world/level/dimension/NetherDimension.hpp>
#include <mc/src/common/world/level/dimension/DimensionHeightRange.hpp>
#include <mc/src/common/world/level/dimension/DimensionBrightnessRamp.hpp>
#include "Nether2BrightnessRamp.hpp"


class ILevel;
class Scheduler;

class Nether2Dimension : public NetherDimension {
public:
    Nether2Dimension(ILevel& level, DimensionType dimId, DimensionHeightRange heightRange, Scheduler& callbackContext, std::string dimensionName)
        : NetherDimension(level, dimId, heightRange, callbackContext, dimensionName) {
        mHasWeather = false;
        mDefaultBrightness.sky = Brightness::MAX;
        mSeaLevel = 31;
        mUltraWarm = false;
        mDimensionBrightnessRamp = std::make_unique<Nether2BrightnessRamp>();
        mDimensionBrightnessRamp->buildBrightnessRamp();
    }
};