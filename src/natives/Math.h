#pragma once
#include <array>
#include <string_view>
#include <vector>

namespace Math
{
	inline std::vector<std::string_view> GetFrameBoundFunctions()
	{
		constexpr std::array<std::string_view, 0> frameFunctions {};
		return std::vector(std::begin(frameFunctions), std::end(frameFunctions));;
	}

	inline std::vector<std::string_view> GetGameBoundFunctions()
	{
		constexpr std::array<std::string_view, 6> gameFunctions
		{
			"acos",
			"asin",
			"cos",
			"pow",
			"sin",
			"tan"
		};
		return std::vector(std::begin(gameFunctions), std::end(gameFunctions));;
	}

	inline std::vector<std::string_view> GetUnboundFunctions()
	{
		constexpr std::array<std::string_view, 7> unboundFunctions
		{
			"abs",
			"atan",
			"Ceiling",
			"DegreesToRadians",
			"Floor",
			"RadiansToDegrees",
			"sqrt"
		};
		return std::vector(std::begin(unboundFunctions), std::end(unboundFunctions));;
	}
}