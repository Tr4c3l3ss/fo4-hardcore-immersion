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

// 5. Основные заголовки CommonLibF4
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"                     // зонтичный заголовок RE

// 6. Конкретные классы — в правильных подпапках
#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/TESCamera.h"          // здесь объявлен RE::PlayerCamera
#include "RE/NetImmerse/NiAVObject.h"
// NiCamera.h отсутствует в CommonLibF4 — удалите эту строку
