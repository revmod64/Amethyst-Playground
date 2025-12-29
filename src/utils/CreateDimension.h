#pragma once

#include <vector>
#include <unordered_map>
#include <string>
#include <functional>

#include <mc/src/common/world/level/dimension/Dimension.hpp>
#include <mc/src/common/world/level/dimension/VanillaDimensions.hpp>

class ILevel;
class Scheduler;

using DimensionFactoryFn = std::function<OwnerPtr<Dimension>(ILevel&, Scheduler&)>;

struct DimensionInfo {
    std::string name;
    int16_t minHeight;
    int16_t maxHeight;
    DimensionType type;

    DimensionInfo(
        std::string name_,
        int16_t minH,
        int16_t maxH
    )
        : name(std::move(name_)),
          minHeight(minH),
          maxHeight(maxH),
          type(0)
    {}
};

//------------------------------- HeightRange -------------------------------

inline std::pair<int16_t, int16_t> setHeightRange(int16_t minH, int16_t maxH) {
    constexpr int16_t DEFAULT_MIN = 0;
    constexpr int16_t DEFAULT_MAX = 320;
    constexpr int16_t ALIGN      = 16;

    if (minH >= maxH || minH % ALIGN != 0 || maxH % ALIGN != 0) {
        Log::Warning(
            "[CustomDimensions] Invalid height range (min={}, max={}), using default {}..{}",
            minH, maxH, DEFAULT_MIN, DEFAULT_MAX
        );
        return { DEFAULT_MIN, DEFAULT_MAX };
    }

    return { minH, maxH };
}

//---------------------------------------------------------------------------

/*
|--------------------------------------------------------------------------
| Inline global storage (C++17)
|--------------------------------------------------------------------------
*/

inline int gNextCustomDimensionId = -1;
inline std::unordered_map<std::string, DimensionInfo> CustomDimensions;
inline std::unordered_map<std::string, DimensionFactoryFn> dimensionFactories;
inline std::unordered_map<std::string, const DimensionType*> dimensionPipelineBaseMap;
inline std::unordered_map<std::string, std::string> dimensionLightBaseMap;

/*
|--------------------------------------------------------------------------
| Registration API
|--------------------------------------------------------------------------
*/

using DimensionUserFactoryFn = std::function<OwnerPtr<Dimension>(ILevel&, Scheduler&, const std::string&)>;

inline int getAndInitNextCustomDimensionId() {
    if (gNextCustomDimensionId != -1)
        return gNextCustomDimensionId;

    int maxId = 0;
    auto* dimMap = VanillaDimensions::DimensionMap;

    for (auto& [name, dim] : dimMap->mRight) {
        if (dim.runtimeID > maxId)
            maxId = dim.runtimeID;
    }

    gNextCustomDimensionId = maxId + 1;

    if (gNextCustomDimensionId == VanillaDimensions::Undefined.runtimeID)
        gNextCustomDimensionId++;

    return gNextCustomDimensionId;
}

inline void registerCustomDimension(
    const std::string& name,
    const std::string& lightBaseType,
    const DimensionType* pipelineBase,
    DimensionUserFactoryFn userFactory,
    int16_t minHeight,
    int16_t maxHeight
) {
    if (CustomDimensions.contains(name)) {
        Log::Warning(
            "[CustomDimensions] Dimension '{}' already registered, skipping",
            name
        );
        return;
    }
    std::string lightType = lightBaseType.empty() ? "overworld" : lightBaseType;
    const DimensionType* baseType =
        pipelineBase ? pipelineBase : &VanillaDimensions::Overworld;

    DimensionFactoryFn wrappedFactory =
        [name, userFactory](ILevel& level, Scheduler& scheduler) {
            return userFactory(level, scheduler, name);
        };

    auto [minH, maxH] = setHeightRange(minHeight, maxHeight);

    int nextId = getAndInitNextCustomDimensionId();

    auto [it, inserted] = CustomDimensions.try_emplace(name, name, minH, maxH);

    it->second.type = DimensionType(nextId);
    gNextCustomDimensionId++;
    
    dimensionLightBaseMap[name] = lightType;
    dimensionPipelineBaseMap[name] = baseType;
    dimensionFactories[name] = wrappedFactory;

    Log::Info(
        "[CustomDimensions] Registered dimension '{}' with ID {}",
        name,
        it->second.type.runtimeID
    );
}

template<std::derived_from<Dimension> T>
DimensionUserFactoryFn makeDimensionFactory();

template<std::derived_from<Dimension> T>
inline void registerCustomDimension(
    const std::string& name,
    const std::string& lightBaseType,
    const DimensionType* pipelineBase,
    int16_t minHeight = 0,
    int16_t maxHeight = 320
) {
    registerCustomDimension(
        name,
        lightBaseType,
        pipelineBase,
        makeDimensionFactory<T>(),
        minHeight,
        maxHeight
    );
}