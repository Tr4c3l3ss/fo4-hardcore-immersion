// ============================================================================
// scaleform.cpp — мост HUD.
// ============================================================================
#include "scaleform.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hud {
        namespace {
                void OnSwfHello(const RE::Scaleform::GFx::FunctionHandler::Params& a_params)
                {
                        LOG("HUD SWF handshake received");
                        state::hudDirty.store(true);
                }
        }

        void RegisterScaleform()
        {
                auto* si = F4SE::GetScaleformInterface();
                if (si) {
                        si->Register("HMD_Hello", OnSwfHello);
                        LOG("scaleform fn registered");
                }
        }

        void PushToHud()
        {
                if (!Settings::g.hudPush || !Settings::g.enabled) {
                        return;
                }
                hal::PushHudState(
                        state::hudInPA.load(std::memory_order_relaxed),
                        state::hudPaModel.load(std::memory_order_relaxed),
                        state::hudHp01.load(std::memory_order_relaxed),
                        state::hudFatigue01.load(std::memory_order_relaxed));
        }
}
