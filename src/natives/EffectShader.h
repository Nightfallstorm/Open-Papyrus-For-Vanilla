#pragma once
#include <array>
#include <string_view>
#include <vector>

namespace EffectShader
{
	inline std::vector<std::string_view> GetFrameBoundFunctions()
	{
		constexpr std::array<std::string_view, 2> frameFunctions{
			"Play",
			"Stop"
		};
		return std::vector(std::begin(frameFunctions), std::end(frameFunctions));
	}

	inline std::vector<std::string_view> GetGameBoundFunctions()
	{
		constexpr std::array<std::string_view, 0> gameFunctions{};
		return std::vector(std::begin(gameFunctions), std::end(gameFunctions));
	}

	inline std::vector<std::string_view> GetUnboundFunctions()
	{
		constexpr std::array<std::string_view, 0> unboundFunctions{};
		return std::vector(std::begin(unboundFunctions), std::end(unboundFunctions));
	}
}
