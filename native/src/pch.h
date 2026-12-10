#pragma once

// 1. Отключаем макросы Windows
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

// 2. Зонтичный PCH CommonLibF4
#include "F4SE/Impl/PCH.h"

// 3. Повторно снимаем макросы (PCH мог их восстановить)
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

// 4. Основные заголовки
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"                     // зонтичный заголовок RE

// 5. Конкретные классы — в правильных подпапках
#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/TESCamera.h"          // содержит RE::PlayerCamera
#include "RE/NetImmerse/NiAVObject.h"
// NiCamera.h в CommonLibF4 отсутствует — не включаем
