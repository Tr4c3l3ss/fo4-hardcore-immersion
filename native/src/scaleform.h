// scaleform.h — мост HUD (SWF) <-> нативный слой.
#pragma once
namespace hmd::hud {
        void RegisterScaleform(); // fscommand-функции, доступные из ActionScript
        void PushToHud();         // отправка состояния из state:: в HUDMenu (per-frame, по флагу)
}
