#include "dllmain.hpp"
#include <string>
#include <amethyst/runtime/ModContext.hpp>
#include <amethyst/Log.hpp>

// Ran when the mod is loaded into the game by AmethystRuntime
ModFunction void Initialize(AmethystContext& ctx) 
{
    Amethyst::InitializeAmethystMod(ctx, std::make_unique<Amethyst::ModInfo>("Amethyst-Playground"));
}