#pragma once

#include <memory>
#include <mc/src-vanilla/vanilla_shared/common/world/level/dimension/TheEndDimension.hpp>
#include <mc/src/common/world/level/dimension/DimensionHeightRange.hpp>
#include <mc/src/common/world/level/dimension/DimensionBrightnessRamp.hpp>


class ILevel;
class Scheduler;

class TheEnd2Dimension : public TheEndDimension {
public:
    TheEnd2Dimension(ILevel& level, DimensionType dimId, DimensionHeightRange heightRange, Scheduler& callbackContext, std::string dimensionName)
        : TheEndDimension(level, dimId, heightRange, callbackContext, dimensionName) {
        mHasWeather = false;
        mDefaultBrightness.sky = Brightness::MAX;
        mSeaLevel = 63;
        mDimensionBrightnessRamp = std::make_unique<DimensionBrightnessRamp>();
        mDimensionBrightnessRamp->buildBrightnessRamp();
    }
};
