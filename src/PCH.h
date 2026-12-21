#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMMNOSOUND

#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"

namespace logger = SKSE::log;

using namespace std::literals;

#define DLLEXPORT __declspec(dllexport)