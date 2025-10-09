#include "ModBlocks.hpp"
#include <amethyst/Log.hpp>
#include <amethyst/runtime/events/RegisterEvents.hpp>
#include <mc/src/common/world/level/block/registry/BlockTypeRegistry.hpp>
#include <mc/src/common/world/level/block/definition/BlockDefinitionGroup.hpp>
#include <mc/src/common/world/item/registry/ItemRegistry.hpp>
#include <mc/src/common/world/item/BlockItem.hpp>
#include <mc/src-client/common/client/renderer/block/BlockGraphics.hpp>

WeakPtr<BlockLegacy> ModBlocks::mTestBlock = nullptr;

void ModBlocks::RegisterModBlocks(RegisterBlocksEvent &ev)
{
    Log::Info("Register Mod Blocks!");

    Material& dirtMaterial = Material::getMaterial(MaterialType::Dirt);
    mTestBlock = BlockTypeRegistry::registerBlock<BlockLegacy>("fx_tests:test_block", ev.blockDefinitions.getNextBlockId(), dirtMaterial);
}

void ModBlocks::RegisterBlockItems(RegisterItemsEvent& ev)
{
    auto& item = *ev.itemRegistry.registerItemShared<BlockItem>(mTestBlock->mNameInfo.mFullName.getString(), mTestBlock->getBlockItemId(), mTestBlock->mNameInfo.mFullName);
    item.setIsHiddenInCommands(ItemCommandVisibility::Visible);
}

void ModBlocks::InitBlockGraphics(InitBlockGraphicsEvent& ev) {
    BlockGraphics* testBlockGraphics = BlockGraphics::createBlockGraphics(mTestBlock->mNameInfo.mFullName.getString(), BlockShape::BLOCK); // use simple block geometry
    testBlockGraphics->setTextureItem("diamond_block", "diamond_block", "diamond_block", "diamond_block", "diamond_block", "diamond_block"); // sets diamond_block texture on all sides
    testBlockGraphics->setDefaultCarriedTextures();
}