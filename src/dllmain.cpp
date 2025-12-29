#include "dllmain.h"
#include <memory>
#include <mc/src/common/world/level/dimension/Dimension.hpp>
#include <mc/src/common/world/level/dimension/VanillaDimensions.hpp>
#include <mc/src/common/world/level/chunk/ChunkSource.hpp>
#include <mc/src/common/world/level/chunk/LevelChunk.hpp>
#include <mc/src/common/world/level/DimensionManager.hpp>
#include <mc/src/common/world/level/levelgen/WorldGenerator.hpp>
#include <mc/src/common/world/level/ChunkPos.hpp>
#include <mc/src/common/world/level/ILevel.hpp>
#include <mc/src/common/world/level/levelgen/structure/StructureFeatureRegistry.hpp>
#include <mc/src/common/world/actor/Actor.hpp>
#include <mc/src/common/nbt/CompoundTag.hpp>
#include <mc/src/common/server/ServerPlayer.hpp>
#include <mc/src/common/dataloadhelper/DefaultDataLoadHelper.hpp>
#include <mc/src/common/network/ServerNetworkHandler.hpp>
#include <mc/src/common/network/packet/ChangeDimensionPacket.hpp>
#include <mc/src/common/world/level/dimension/DimensionBrightnessRamp.hpp>
#include <mc/src-vanilla/vanilla_shared/common/world/level/dimension/VanillaDimensionFactory.hpp>
#include <mc/src-deps/core/utility/NonOwnerPointer.hpp>
#include "utils/CreateDimension.h"
#include "utils/CommandRegistry.h"
#include "utils/F3Screen.hpp"
#include "DimensionRegistry.h"

class ILevel;
class Scheduler;

void initializeCustomDimensions() {
    AddDimensions();
}

SafetyHookInline _registerDimensionTypes;

void registerDimensionTypes(OwnerPtrFactory<Dimension, ILevel&, Scheduler&>* factory, void* a, void* b, void* c) {
    _registerDimensionTypes.call(factory, a, b, c);

    for (const auto& [name, cdim] : CustomDimensions) {
        if (!VanillaDimensions::DimensionMap->contains(name)) {
            VanillaDimensions::DimensionMap->emplace(name, cdim.type);
        }

        auto it = dimensionFactories.find(name);
        if (it != dimensionFactories.end()) {
            factory->registerFactory(name, it->second);
        } else {
            AssertFail("No factory registered for '{}' dimension", name);
        }
    }
}

SafetyHookInline _VanillaDimensions_toString;

std::string VanillaDimensions_toString(const DimensionType& dimId) {
    for (const auto& [name, cdim] : CustomDimensions) {
        if (dimId.runtimeID == cdim.type.runtimeID) {
            return cdim.name;
        }
    }

    if (dimId.runtimeID == 0) return "overworld";
    if (dimId.runtimeID == 1) return "nether";
    if (dimId.runtimeID == 2) return "the end";
    if (dimId.runtimeID == 3) return "undefined";

    AssertFail("Unknown DimensionType: {}", dimId.runtimeID);
}

SafetyHookInline _VanillaDimensions_toSerializedInt;

struct UnknownType {
    short someShort;
    std::string biome;
    DimensionType dimId;
};

void serializeDimID(UnknownType& ukn, BinaryStream& stream) {
    Log::Info("{} {} {}", ukn.someShort, ukn.biome, ukn.dimId.runtimeID);
    stream.write<short>(0);
    stream.writeString("plains");
    stream.writeUnsignedVarInt32(ukn.dimId.runtimeID * 2);
}

SafetyHookInline _registerLightImageBuilders;

void registerLightImageBuilders(Factory<BaseLightTextureImageBuilder, Level&, Scheduler&>* factory) {
    _registerLightImageBuilders.call(factory);

    for (const auto& [name, cdim] : CustomDimensions) { 
        const std::string& base = dimensionLightBaseMap[name];

        if (factory->mFactoryMap.find(base) != factory->mFactoryMap.end()) {
            auto& baseFunc = factory->mFactoryMap[base];
            factory->registerFactory(name, baseFunc);
            Log::Info("'{}' light generation was assigned to the '{}' dimension", base, name);
        } else {
            Log::Warning("No base '{}' light generation  has been found for the '{}' dimension", base, name);
        }
    }

    Log::Info("registerLightImageBuilders - completed");
}

SafetyHookInline _createWorldPipelineDescription;

void* createWorldPipelineDescription(void* a1, void* a2, const DimensionType* dimId, void* lightingType, void* lightBuilder) {
    for (const auto& [name, cdim] : CustomDimensions) {
        if (dimId->runtimeID == cdim.type.runtimeID) {
            auto it = dimensionPipelineBaseMap.find(name);
            const DimensionType* newDimId = nullptr;

            if (it != dimensionPipelineBaseMap.end()) {
                newDimId = it->second;
            } else {
                newDimId = &VanillaDimensions::Overworld;
            }

            return _createWorldPipelineDescription.call<void*>(a1, a2, newDimId, lightingType, lightBuilder);
        }
    }

    return _createWorldPipelineDescription.call<void*>(a1, a2, dimId, lightingType, lightBuilder);
}

SafetyHookInline _addEnumValuesInternal;

int64_t hook_addEnumValuesInternal(
    CommandRegistry* self,
    int64_t* returnStorage,
    const std::string& name,
    const std::vector<std::pair<std::string, uint64_t>>& strings,
    Bedrock::typeid_t* type,
    bool (CommandRegistry::*parse)(
        void*,
        const CommandRegistry::ParseToken&,
        const CommandOrigin&,
        int,
        std::string&,
        std::vector<std::string>&
    ) const
) {
    //Log::Info("========== hook_addEnumValuesInternal ==========");
    //Log::Info("Enum name: {}", name);
    //Log::Info("ReturnStorage: 0x{:X}", reinterpret_cast<uintptr_t>(returnStorage));
    //Log::Info("Registry ptr: 0x{:X}", reinterpret_cast<uintptr_t>(self));
    //Log::Info("Typeid (raw ptr): 0x{:X}", reinterpret_cast<uintptr_t>(type));
    //Log::Info("Parse function: 0x{:X}", reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(&parse)));

    //for (const auto& [enumStr, enumVal] : strings) {
    //    Log::Info("Enum Value -> name: '{}', value: {}", enumStr, enumVal);
    //}
    
    int64_t result;

    if (name == "Dimension") {
        auto modifiedStrings = strings;
        modifiedStrings.reserve(modifiedStrings.size() + CustomDimensions.size());

        if (!CustomDimensions.empty()) {
            for (const auto& [name_, cdim] : CustomDimensions) {
                bool alreadyRegistered = std::any_of(strings.begin(), strings.end(),
                    [&](const auto& pair) { return pair.first == cdim.name; });


                if (!alreadyRegistered) {
                    Log::Info("Adding custom dimension: {} -> {}", cdim.name, cdim.type.runtimeID);
                    modifiedStrings.emplace_back(cdim.name, cdim.type.runtimeID);                                    
                }
            }
        }
       
        for (const auto& [enumStr, enumVal] : modifiedStrings) {
            Log::Info("Enum Value -> name: '{}', value: {}", enumStr, enumVal);
        }

        result = _addEnumValuesInternal.fastcall<int64_t>(self, returnStorage, name, modifiedStrings, type, parse);
        //Log::Info("Return the result of the call to custom dimension register: 0x{:X}", result);

    } else {
        result = _addEnumValuesInternal.fastcall<int64_t>(self, returnStorage, name, strings, type, parse);
        //Log::Info("Original call returned: 0x{:X}", result);
    }

    return result;
}

int resolveDecDimID(int value) {
    for (const auto& [name, cdim] : CustomDimensions) {
        if (value == cdim.type.runtimeID - 1) {
            return cdim.type.runtimeID;
        }
    }
    return VanillaDimensions::Undefined.runtimeID;
}

int resolveDimID(int value) {
    for (const auto& [name, cdim] : CustomDimensions) {
        if (value == cdim.type.runtimeID) {
            return cdim.type.runtimeID;
        }
    }

    if (value == VanillaDimensions::Undefined.runtimeID - 1) {
        return VanillaDimensions::Undefined.runtimeID - 1;
    }

    return VanillaDimensions::Undefined.runtimeID;
}

int resolveEncodeDimID(int value) {
    for (const auto& [name, cdim] : CustomDimensions) {
        if (value == cdim.type.runtimeID) {
            return cdim.type.runtimeID * 2;
        }
    }

    return (VanillaDimensions::Undefined.runtimeID) * 2;
}

SafetyHookMid _infromSerializedInt;

void infromSerializedInt(safetyhook::Context& ctx){
    ctx.rax = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rcx)));
}

SafetyHookMid _readSpawnDimension;                                                          //Player::readAdditionalSaveData -> "SpawnDimension"

void readSpawnDimension(safetyhook::Context& ctx){
    ctx.rax = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rcx)));
}

SafetyHookMid _getLastDeathDimension;                                                       //Player::getLastDeathDimension

void getLastDeathDimension(safetyhook::Context& ctx){
    ctx.rax = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rcx)));
}

SafetyHookMid _dimensionTransferCommand;                                                    //DimensionTransferCommand

void dimensionTransferCommand(safetyhook::Context& ctx){
    ctx.rax = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _readDimensionId;                                                             //Player::readAdditionalSaveData -> "DimensionId"

void readDimensionId(safetyhook::Context& ctx){
    ctx.rbx = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rcx)));
}

SafetyHookMid _readDeathDimension;                                                          //Player::readAdditionalSaveData -> "DeathDimension"

void readDeathDimension(safetyhook::Context& ctx){
    ctx.rbx = static_cast<uint64_t>(resolveDecDimID(static_cast<int>(ctx.rcx)));
}

SafetyHookMid _addSpawnDimension;                                                           //Player::addAdditionalSaveData -> "SpawnDimension"

void addSpawnDimension(safetyhook::Context& ctx){
    ctx.rbx += static_cast<uint64_t>(resolveDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _addDimensionId;                                                              //Player::addAdditionalSaveData -> "DimensionId"

void addDimensionId(safetyhook::Context& ctx){ 
    ctx.rdi += static_cast<uint64_t>(resolveDimID(static_cast<int>(ctx.rbx)));
}

SafetyHookMid _setLastDeathDimension;                                                       //Player::readAdditionalSaveData -> Player::setLastDeathDimension

void setLastDeathDimension(safetyhook::Context& ctx){
    ctx.r8 = static_cast<uint64_t>(resolveDimID(static_cast<int>(ctx.rdx)));
}

SafetyHookMid _saveLastDeathLocation;                                                       //Player::addAdditionalSaveData-> Player::saveLastDeathLocation

void saveLastDeathLocation(safetyhook::Context& ctx){
    ctx.rbx = static_cast<uint64_t>(resolveDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inLevelChunkPacket_Write;

void inLevelChunkPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inSubchunkPacket_Write;

void inSubchunkPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inSubchunkRequestPacket_Write;

void inSubchunkRequestPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inChangeDimensionPacket_Write;

void inChangeDimensionPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inRemoveVolumeEntityPacket_Write;

void inRemoveVolumeEntityPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}

SafetyHookMid _inAddVolumeEntityPacket_Write;

void inAddVolumeEntityPacket_Write(safetyhook::Context& ctx){
    ctx.rdx = static_cast<uint64_t>(resolveEncodeDimID(static_cast<int>(ctx.rax)));
}


ModFunction void Initialize(AmethystContext& ctx, const Amethyst::Mod& mod) {
    
    Amethyst::InitializeAmethystMod(ctx, mod);
    initializeCustomDimensions();

    auto& hooks  = Amethyst::GetHookManager();
    auto& events = Amethyst::GetEventBus();

    events.AddListener<AfterRenderUIEvent>(&RenderF3);

    hooks.CreateHookAbsolute(_registerDimensionTypes, SlideAddress(0x40818E0), &registerDimensionTypes);
    hooks.CreateHookAbsolute(_VanillaDimensions_toString, SigScan("40 53 48 83 EC ? 4C 63 02"), &VanillaDimensions_toString);
    hooks.CreateHookAbsolute(_VanillaDimensions_toSerializedInt, SigScan("48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8B DA 48 8B F9 0F B7 11"), &serializeDimID);
    hooks.CreateHookAbsolute(_registerLightImageBuilders, SlideAddress(0x3FE9B30), &registerLightImageBuilders);
    hooks.CreateHookAbsolute(_createWorldPipelineDescription, SigScan("48 89 5C 24 ? 57 48 83 EC ? 66 C7 41"), &createWorldPipelineDescription);
    hooks.CreateHookAbsolute(_addEnumValuesInternal, SlideAddress(0x1C10A70), &hook_addEnumValuesInternal);
    hooks.CreateMidHookAbsolute(_infromSerializedInt, SlideAddress(0x2FC4D60), &infromSerializedInt, true);
    hooks.CreateMidHookAbsolute(_readSpawnDimension, SlideAddress(0x2740C4F), &readSpawnDimension, true);
    hooks.CreateMidHookAbsolute(_getLastDeathDimension, SlideAddress(0x2757570), &getLastDeathDimension, true);
    hooks.CreateMidHookAbsolute(_dimensionTransferCommand, SlideAddress(0x1AD6879), &dimensionTransferCommand, true);
    hooks.CreateMidHookAbsolute(_readDimensionId, SlideAddress(0x174B0CC), &readDimensionId, true);
    hooks.CreateMidHookAbsolute(_readDeathDimension, SlideAddress(0x2757B1C), &readDeathDimension, true);
    hooks.CreateMidHookAbsolute(_addSpawnDimension, SlideAddress(0x27424F1), &addSpawnDimension, true);
    hooks.CreateMidHookAbsolute(_addDimensionId, SlideAddress(0x27428EC), &addDimensionId, true);
    hooks.CreateMidHookAbsolute(_setLastDeathDimension, SlideAddress(0x275760A), &setLastDeathDimension, true);
    hooks.CreateMidHookAbsolute(_saveLastDeathLocation, SlideAddress(0x2757D53), &saveLastDeathLocation, true);
    hooks.CreateMidHookAbsolute(_inLevelChunkPacket_Write, SlideAddress(0x15A174A), &inLevelChunkPacket_Write, true);
    hooks.CreateMidHookAbsolute(_inSubchunkPacket_Write, SlideAddress(0x15D09DB), &inSubchunkPacket_Write, true);
    hooks.CreateMidHookAbsolute(_inSubchunkRequestPacket_Write, SlideAddress(0x15D1B4B), &inSubchunkRequestPacket_Write, true);
    hooks.CreateMidHookAbsolute(_inChangeDimensionPacket_Write, SlideAddress(0x1713A94), &inChangeDimensionPacket_Write, true);
    hooks.CreateMidHookAbsolute(_inRemoveVolumeEntityPacket_Write, SlideAddress(0x15B9F5F), &inRemoveVolumeEntityPacket_Write, true);
    hooks.CreateMidHookAbsolute(_inAddVolumeEntityPacket_Write, SlideAddress(0x1707839), &inAddVolumeEntityPacket_Write, true);

}
