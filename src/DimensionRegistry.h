#pragma once
#include "utils/CreateDimension.h"
#include "utils/CreateFactory.h"
#include <mc/src/common/world/level/dimension/VanillaDimensions.hpp>
#include "dimensions/overworld2/Overworld2Dimension.hpp"
#include "dimensions/nether2/Nether2Dimension.hpp"
#include "dimensions/theend2/TheEnd2Dimension.hpp"

inline void registerAllCustomDimensions() {

    registerCustomDimension<Overworld2Dimension>(
        "overworld2",
        "overworld",
        &VanillaDimensions::Overworld,
        -64,
        320
    );

    registerCustomDimension<Nether2Dimension>(
        "nether2",
        "nether",
        &VanillaDimensions::Nether,
        0,
        256
    );

    registerCustomDimension<TheEnd2Dimension>(
        "theend2",
        "the end",
        &VanillaDimensions::TheEnd,
        0,
        320
    );
}

inline void AddDimensions() {
    registerAllCustomDimensions();
}
