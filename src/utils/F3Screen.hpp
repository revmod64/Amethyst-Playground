#pragma once
#include <mc/src-client/common/client/gui/ScreenView.hpp>
#include <mc/src-client/common/client/renderer/screen/MinecraftUIRenderContext.hpp>
#include <mc/src-client/common/client/game/IClientInstance.hpp>
#include <mc/src-client/common/client/player/LocalPlayer.hpp>
#include <mc/src/common/world/level/dimension/Dimension.hpp>
#include <mc/src-deps/core/math/Color.hpp>
#include <amethyst/runtime/events/RenderingEvents.hpp>

void RenderF3(AfterRenderUIEvent& event) {
	LocalPlayer* player = event.ctx.mClient->getLocalPlayer();
	if (!player) return;

	const Dimension& dimension = player->getDimensionConst();
	dimension.getId();

	//Log::Info("{}", dimension.getDimensionId());

	std::string text = std::format("Dimension Info:\n  dimension: {}\n  dimension ID: {}", dimension.getId(), dimension.getDimensionId().runtimeID);
	RectangleArea rect{ 2.0f, 100.0f, 40.0f, 100.0f };

	TextMeasureData textData(1.0f, 1, false, false, false);
	CaretMeasureData caretData(0, false);

	event.ctx.drawDebugText(rect, text, mce::Color::BLACK, 1.0f, ui::TextAlignment::Left, textData, caretData);
	event.ctx.flushText(0.0);
}