#include "ModBlocks.hpp"
#include <amethyst/Log.hpp>
#include <amethyst/runtime/events/RegisterEvents.hpp>
#include <mc/src/common/world/level/block/registry/BlockTypeRegistry.hpp>
#include <mc/src/common/world/level/block/definition/BlockDefinitionGroup.hpp>
#include <mc/src/common/world/item/registry/ItemRegistry.hpp>
#include <mc/src/common/world/item/BlockItem.hpp>

WeakPtr<BlockLegacy> ModBlocks::mTestBlock = nullptr;

void ModBlocks::RegisterModBlocks(RegisterBlocksEvent &ev)
{
    Log::Info("Register Mod Blocks!");

    Material& dirtMaterial = Material::getMaterial(MaterialType::Dirt);
    short newId = ++ev.blockDefinitions.mLastBlockId;
    Log::Info("last block id {}", newId);

    mTestBlock = BlockTypeRegistry::registerBlock<BlockLegacy>("fx_tests:test_block", newId, dirtMaterial);
    Log::Info("block id {} {}", mTestBlock->mID, offsetof(BlockLegacy, mID));
    mTestBlock->mIsVanilla = false;
}

void ModBlocks::RegisterBlockItems(RegisterItemsEvent& ev)
{
    Log::Info("Block item: {}", mTestBlock->mNameInfo.mFullName.getString());
    auto& item = *ev.itemRegistry.registerItemShared<BlockItem>(mTestBlock->mNameInfo.mFullName.getString(), mTestBlock->getBlockItemId(), mTestBlock->mNameInfo.mFullName);

    if (item.mLegacyBlock->isAir()) {
        Log::Error("Registering failed for {}", item.getFullItemName());
    }

    Log::Info("{}", item.mFullName.getString());

    item.setIsHiddenInCommands(ItemCommandVisibility::Visible);
    item.setCategory(CreativeItemCategory::Nature);
    
}
