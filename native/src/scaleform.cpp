#include "pch.h"        // Обязательно первым
#include "scaleform.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hud {
        void RegisterScaleform()
        {
                // Заглушка для Scaleform, чтобы сборка прошла. API требует уточнения.
                LOG("scaleform registration skipped (pending API)");
        }

        void PushToHud()
        {
                if (!Settings::g.hudPush || !Settings::g.enabled) return;
                hal::PushHudState(
                        state::hudInPA.load(std::memory_order_relaxed),
                        state::hudPaModel.load(std::memory_order_relaxed),
                        state::hudHp01.load(std::memory_order_relaxed),
                        state::hudFatigue01.load(std::memory_order_relaxed));
        }
}
