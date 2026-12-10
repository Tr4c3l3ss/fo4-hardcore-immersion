// pch.h — минимум зависимостей. CommonLibF4 подключается тут (одна точка правки).
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include <cmath>
#include <string>
#include <vector>

// [verify] Составные заголовки CommonLibF4 (ветка ng). Если в актуальной
// ревизии пути/состав отличаются — править ТОЛЬКО здесь.
#include "RE/F/Fallout4.h"   // весь RE::* движок
#include "F4SE/F4SE.h"       // QueryInterface, TaskInterface, Papyrus...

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
