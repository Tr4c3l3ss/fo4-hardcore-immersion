#pragma once

// Отключаем макросы Windows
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

// Зонтичный PCH CommonLibF4
#include "F4SE/Impl/PCH.h"

// Повторно снимаем макросы (PCH мог их восстановить)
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

// Основные заголовки F4SE и RE
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"

// Заголовки для используемых классов
#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/TESCamera.h"
#include "RE/Bethesda/UI.h"
#include "RE/Bethesda/InputEvent.h"
#include "RE/Bethesda/BSInputDeviceManager.h"
#include "RE/Bethesda/BSScript.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint3.h"
#include "RE/NetImmerse/NiPoint4.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

// Литералы для string_view
using namespace std::literals;
