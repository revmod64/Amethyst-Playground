#include "ModBlocks.hpp"
#include <amethyst/Log.hpp>
#include <amethyst/runtime/ModContext.hpp>
#include <amethyst/runtime/events/RegisterEvents.hpp>
#include <mc/src/common/world/level/block/registry/BlockTypeRegistry.hpp>
#include <mc/src/common/world/level/block/definition/BlockDefinitionGroup.hpp>
#include <mc/src/common/world/item/registry/ItemRegistry.hpp>
#include <mc/src/common/world/item/BlockItem.hpp>
#include <mc/src-client/common/client/renderer/block/BlockGraphics.hpp>

WeakPtr<BlockLegacy> ModBlocks::mTestBlock = nullptr;

class TestBlock : public BlockLegacy {
public:
    TestBlock(const std::string& nameId, short id, const Material& material)
        : BlockLegacy(nameId, id, material) {}

    virtual void onStandOn(EntityContext& unk0, const BlockPos& unk1) const override {
        Log::Info("onStandOn!");
    }
};

void ModBlocks::RegisterModBlocks(RegisterBlocksEvent &ev)
{
    Log::Info("Register Mod Blocks!");

    Material& dirtMaterial = Material::getMaterial(MaterialType::Dirt);
    mTestBlock = BlockTypeRegistry::registerBlock<TestBlock>("fx_tests:test_block", ev.blockDefinitions.getNextBlockId(), dirtMaterial);
}

void ModBlocks::RegisterBlockItems(RegisterItemsEvent& ev)
{
    auto& item = *ev.itemRegistry.registerItemShared<BlockItem>(mTestBlock->mNameInfo.mFullName.getString(), mTestBlock->getBlockItemId(), mTestBlock->mNameInfo.mFullName);
    item.setIsHiddenInCommands(ItemCommandVisibility::Visible);

    auto& construction = ev.mCreativeItemRegistry.GetVanillaCategory(CreativeItemCategory::Construction);
    construction.AddCreativeItem(*mTestBlock);
}

void ModBlocks::InitBlockGraphics(InitBlockGraphicsEvent& ev) {
    BlockGraphics* testBlockGraphics = BlockGraphics::createBlockGraphics(mTestBlock->mNameInfo.mFullName.getString(), BlockShape::BLOCK);
    testBlockGraphics->setTextureItem("fx_tests:test_block");
    testBlockGraphics->setDefaultCarriedTextures();
}