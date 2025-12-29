#pragma once
#include "CreateDimension.h"
#include <mc/src/common/world/level/dimension/Dimension.hpp>
#include <mc/src/common/world/level/dimension/DimensionHeightRange.hpp>

template<std::derived_from<Dimension> T>
DimensionUserFactoryFn makeDimensionFactory() {
    return [](ILevel& level, Scheduler& scheduler, const std::string& name)
        -> OwnerPtr<Dimension>
    {
        auto it = CustomDimensions.find(name);

        if (it != CustomDimensions.end()) {
            const auto& cdim = it->second;

            DimensionHeightRange heightRange{
                cdim.minHeight,
                cdim.maxHeight
            };

            return OwnerPtr<Dimension>(
                std::make_shared<T>(
                    level,
                    cdim.type,
                    heightRange,
                    scheduler,
                    cdim.name
                )
            );
        }

        AssertFail("Unknown Dimension name: {}", name);
    };
}