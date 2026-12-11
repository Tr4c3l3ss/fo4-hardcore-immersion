// pch.h — единая точка включения движковых заголовков.
// Всё RE::*/F4SE::* тянутся зонтичными заголовками CommonLibF4 (ветка
// community): F4SE/F4SE.h и RE/Fallout.h. Специфические пути include
// НЕ используем — они зависят от структуры include-дерева и при смене
// ветки CommonLibF4 ломаются (что и произошло с RE/B/... и RE/N/...).
#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#pragma warning(push)
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"
#pragma warning(pop)

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

using namespace std::literals;
