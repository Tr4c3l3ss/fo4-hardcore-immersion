// ============================================================================
// scaleform.cpp — мост HUD.
//
// Направления обмена с HUDMenu.swf (см. docs/hud-swf-guide.md):
//   SWF -> DLL : fscommand("HMD_Hello")   — SWF сигналит, что патч жив
//   DLL -> SWF : Invoke("HMD_OnState", inPA, paModel, hp01, fatigue01)
//
// Push-модель: Papyrus кладёт состояние в state::, per-frame таск пушит
// в SWF только когда состояние менялось (hudDirty). Никаких поллингов
// из ActionScript — меньше работы у Scaleform, ровнее FPS.
// ============================================================================
#include "scaleform.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hud {
        namespace {
                // [verify] Регистрация fscommand-функции Scaleform в CommonLibF4:
                // F4SE::GetScaleformInterface()->Register("HMD_Hello", callback)
                void OnSwfHello(const RE::GFx::FunctionParameters& a_params) // [verify]
                {
                        LOG("HUD SWF handshake received");
                        state::hudDirty.store(true); // немедленно ответить актуальным состоянием
                }
        }

        void RegisterScaleform()
        {
                auto* si = F4SE::GetScaleformInterface();                // [verify]
                if (si) {
                        si->Register("HMD_Hello", OnSwfHello);               // [verify]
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
