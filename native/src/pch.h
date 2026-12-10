// pch.h
#pragma once

// 1. NOMINMAX должен быть определён ДО любого включения <windows.h>.
//    Это уберёт ошибки C2059/C2589, связанные с min/max.
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>

#include <atomic>
#include <cmath>
#include <string>
#include <vector>

// 2. "Зонтичный" PCH от CommonLibF4. Он подтягивает базовые заголовки.
#include "F4SE/Impl/PCH.h"

// 3. Основные заголовки, которые точно есть.
#include "RE/Fallout.h"
#include "F4SE/F4SE.h"

// 4. Для конкретных классов используйте пути с подпапками.
//    В вашей версии библиотеки PlayerCharacter лежит в RE/P/.
#include "RE/P/PlayerCharacter.h"
#include "RE/P/PlayerCamera.h"

// NiAVObject и NiCamera, скорее всего, лежат в RE/N/.
#include "RE/N/NiAVObject.h"
#include "RE/N/NiCamera.h"

// Остальные заголовки (UI, IMenu, ButtonEvent и т.д.) подключайте,
// только если они действительно нужны и вы уверены в их пути.
