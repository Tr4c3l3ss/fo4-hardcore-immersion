// scaleform.cpp — мост HUD.
//
// Направления обмена с HUDMenu.swf (см. docs/hud-swf-guide.md):
//   SWF -> DLL : fscommand("HMD_Hello")   — SWF сигналит, что патч жив
//   DLL -> SWF : Invoke("HMD_OnState", inPA, paModel, hp01, fatigue01)
//
// Push-модель: Papyrus кладёт состояние в state::, per-frame таск пушит
// в SWF только когда состояние менялось (hudDirty). Никаких поллингов
// из ActionScript — меньше работы у Scaleform, ровнее FPS.
//
// Сверено с CommonLibF4 (community), F4SE/Interfaces.h:
//   ScaleformInterface::Register(stl::zstring, RegisterCallback*)
//   RegisterCallback = bool F4SEAPI(RE::Scaleform::GFx::Movie*, RE::Scaleform::GFx::Value*)
//   (GFx::FunctionParameters из старого API в этой ветке НЕТ).
// Сам Invoke живёт в hal_fo4.cpp::PushHudState — слой контакта с движком.
#include "pch.h"
#include "scaleform.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::hud {
        namespace {
                // Регистрация fscommand-функции Scaleform.
                // Возвращаем true — аргументы a_view/a_args хендшейку не нужны.
                bool OnSwfHello(RE::Scaleform::GFx::Movie* /*a_view*/, RE::Scaleform::GFx::Value* /*a_args*/)
                {
                        LOG("HUD SWF handshake received");
                        state::hudDirty.store(true); // немедленно ответить актуальным состоянием
                        return true;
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
                // Молча: false означает «HUD не пропатчен/меню нет» — не спамим логом.
                (void)hal::PushHudState(
                        state::hudInPA.load(std::memory_order_relaxed),
                        state::hudPaModel.load(std::memory_order_relaxed),
                        state::hudHp01.load(std::memory_order_relaxed),
                        state::hudFatigue01.load(std::memory_order_relaxed));
        }
}
