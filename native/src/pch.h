#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#ifdef MEM_RELEASE
#undef MEM_RELEASE
#endif
#ifdef PAGE_EXECUTE_READWRITE
#undef PAGE_EXECUTE_READWRITE
#endif

#include <atomic>
#include <cmath>
#include <string>
#include <string_view>
#include <vector>

#include "F4SE/Impl/PCH.h"

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#ifdef MEM_RELEASE
#undef MEM_RELEASE
#endif
#ifdef PAGE_EXECUTE_READWRITE
#undef PAGE_EXECUTE_READWRITE
#endif

#include "F4SE/F4SE.h"
#include "RE/Fallout.h"

// Актуальные пути заголовков CommonLibF4 (НЕ RE/Bethesda/...)
#include "RE/B/PlayerCharacter.h"
#include "RE/B/TESCamera.h"
#include "RE/B/UI.h"
#include "RE/B/InputEvent.h"
#include "RE/B/BSInputDeviceManager.h"
#include "RE/B/BSScript.h"
#include "RE/N/NiAVObject.h"
#include "RE/N/NiMatrix3.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiPoint4.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

using namespace std::literals;

// Литералы для string_view
using namespace std::literals;
