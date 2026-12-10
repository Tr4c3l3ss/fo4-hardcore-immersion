#include "scaleform.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hud {
        namespace {
                // ScaleformInterface::Register ожидает сигнатуру bool(RE::GFxMovieView*, RE::GFxValue*)
                bool OnSwfHello(RE::GFxMovieView* a_view, RE::GFxValue* a_root)
                {
                        LOG("HUD SWF handshake received");
                        state::hudDirty.store(true);
                        return true;
                }
        }

        void RegisterScaleform()
        {
                auto* si = F4SE::GetScaleformInterface();
                if (si) {
                        // Порядок аргументов: callback, name (согласно SKSE/CommonLibSSE)
                        si->Register(OnSwfHello, "HMD_Hello");
                        LOG("scaleform fn registered");
                }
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
