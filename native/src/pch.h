// pch.h — минимум зависимостей. CommonLibF4 подключается тут (одна точка правки).
#pragma once

// WIN32_LEAN_AND_MEAN и NOMINMAX уже заданы в CMakeLists.txt через
// target_compile_definitions — здесь их дублировать не нужно.
#include <windows.h>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>

// Заголовки CommonLibF4.
// Если RE/Fallout.h существует в вашей ревизии — он заменит всё, что ниже.
// Если нет — удалите эту строку, индивидуальные include'ы ниже уже покрывают нужное.
#include "RE/Fallout.h"
#include "F4SE/F4SE.h"

#include "RE/N/NiAVObject.h"
#include "RE/N/NiCamera.h"
#include "RE/N/NiPoint3.h"
#include "RE/N/NiMatrix3.h"
#include "RE/U/UI.h"
#include "RE/I/IMenu.h"
#include "RE/B/ButtonEvent.h"
#include "RE/B/BSInputDeviceManager.h"
#include "RE/P/PlayerCamera.h"
#include "RE/P/PlayerCharacter.h"
