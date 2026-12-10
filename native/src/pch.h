// pch.h — минимум зависимостей.
#pragma once

// 1. Сначала определяем NOMINMAX, чтобы <windows.h> не определял min/max.
#ifndef NOMINMAX
#define NOMINMAX
#endif

// 2. WIN32_LEAN_AND_MEAN уже задан в CMakeLists.txt, дублировать не нужно,
//    но если оставляете — оберните в #ifndef.
#include <windows.h>

#include <atomic>
#include <cmath>
#include <string>
#include <vector>

// 3. Используйте "зонтичный" PCH от CommonLibF4. Он подтянет нужные
//    базовые заголовки (RE::* и F4SE::*).
#include "F4SE/Impl/PCH.h"

// 4. Основные заголовки, которые точно есть в CommonLibF4.
#include "RE/Fallout.h"      // если он существует в вашей ревизии, иначе удалите эту строку
#include "F4SE/F4SE.h"

// 5. Для конкретных классов используйте пути, которые точно есть в библиотеке.
//    Например, PlayerCharacter и PlayerCamera обычно лежат в RE/.
#include "RE/PlayerCharacter.h"
#include "RE/PlayerCamera.h"
// NiAVObject и NiCamera можно попробовать подключить так:
// #include "RE/NiAVObject.h"   // без подпапки N/
// #include "RE/NiCamera.h"     // без подпапки N/

// Остальные заголовки (UI, IMenu, ButtonEvent и т.д.) подключайте,
// только если они действительно нужны и вы уверены в их пути.
