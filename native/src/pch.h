#pragma once

// 1. Отключаем макросы min/max и подтягиваем <windows.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <atomic>
#include <cmath>
#include <string>
#include <vector>

// 2. Снимаем макросы, которые <windows.h> определил (даже с NOMINMAX)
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

// 3. Зонтичный PCH от CommonLibF4 (может снова включить <windows.h>)
#include "F4SE/Impl/PCH.h"

// 4. Повторно снимаем макросы — на случай, если PCH их восстановил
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

// 6. Если Fallout.h не включает PlayerCharacter — подключаем точечно:
#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/PlayerCamera.h"
#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiCamera.h"
