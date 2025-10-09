#include "dllmain.hpp"
#include "items/ModItems.hpp"
#include "blocks/ModBlocks.hpp"
#include <amethyst/runtime/events/InputEvents.hpp>

void RegisterInputs(RegisterInputsEvent& ev) {
    Amethyst::InputAction& test = ev.inputManager.RegisterNewInput("test", { 'C' }, true, Amethyst::KeybindContext::Screen);

    test.addButtonDownHandler([](FocusImpact focus, ClientInstance& client) {
        Log::Info("screen button pressed!");
        return Amethyst::InputPassthrough::Consume;
        });
}

// Ran when the mod is loaded into the game by AmethystRuntime
ModFunction void Initialize(AmethystContext& ctx, const Amethyst::Mod& mod) 
{
    // Initialize Amethyst mod backend
    Amethyst::InitializeAmethystMod(ctx, mod);

    auto& hooks = Amethyst::GetHookManager();

    Amethyst::EventBus& bus = Amethyst::GetEventBus();
    bus.AddListener<RegisterItemsEvent>(&ModItems::RegisterItems);
    bus.AddListener<RegisterBlocksEvent>(&ModBlocks::RegisterModBlocks);
    bus.AddListener<RegisterItemsEvent>(&ModBlocks::RegisterBlockItems);
    bus.AddListener<InitBlockGraphicsEvent>(ModBlocks::InitBlockGraphics);
    bus.AddListener<RegisterInputsEvent>(&RegisterInputs);
}