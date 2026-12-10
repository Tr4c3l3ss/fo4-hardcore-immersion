// ============================================================================
//  HMD_F4SE — нативный слой мода Hardcore Immersion Suite (Fallout 4 NG)
//
//  Состав:
//    [Camera]  BodyCAM-связка: оружие ведёт, камера догоняет (порог + lerp)
//              + смещение камеры к уровню глаз (fHeadOffsetZ)
//    [Lean]    визуальные наклоны Q/E (камера, БЕЗ движения капсулы)
//    [Inertia] пружинная инерция FP-оружия (lag за движением)
//    [Hud]     мост Papyrus -> HUDMenu.swf через Invoke("HMD_OnState", ...)
//
//  Требования: Fallout4 NG (1.10.980+), F4SE 0.7.x, CommonLibF4 (ветка ng).
//
//  ВАЖНО: весь контакт с движком изолирован в hal_fo4.cpp — только там
//  стоят точки [verify], которые первая CI-сборка сверит с актуальными
//  заголовками CommonLibF4. Математика и конечные автоматы здесь — финальные.
// ============================================================================
#include "pch.h"
#include "log.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "camera.h"
#include "lean.h"
#include "inertia.h"
#include "scaleform.h"
#include "papyrus.h"

using namespace hmd;

namespace {
        // Самоперерегистрирующаяся задача на каждый кадр (render thread).
        // Один таск на все нативные модули — ноль вызовов Papyrus в горячем пути.
        void PerFrameTick()
        {
                if (state::playerActive.load(std::memory_order_relaxed)) {
                        camera::Tick();
                        lean::Tick();
                        inertia::Tick();
                }
                if (state::hudDirty.exchange(false)) {
                        hud::PushToHud();
                }
                F4SE::GetTaskInterface()->AddTask(PerFrameTick);  // [verify] интерфейс задач
        }
}

// --- Точка входа F4SE -------------------------------------------------------
extern "C" __declspec(dllexport) const F4SE::PluginInfo* F4SEPlugin_Query(
        const F4SE::QueryInterface* a_f4se,
        F4SE::PluginInfo*           a_info)
{
        a_info->infoVersion = F4SE::PluginInfo::kVersion;
        a_info->name        = "HMD_F4SE";
        a_info->version     = 1;

        if (a_f4se->IsEditor()) {
                return nullptr;
        }
        const auto rt = a_f4se->GetRuntimeVersion();
        LOG("runtime %s", rt.String().c_str());                 // [verify] Version::String()
        // NG-сборка: 1.10.980 и новее. На old-gen честно отказываемся.
        if (rt < REL::Version{ 1, 10, 980, 0 }) {               // [verify] REL::Version
                LOG("ERROR: требуется Next-Gen (>= 1.10.980)");
                return nullptr;
        }
        return a_f4se;
}

extern "C" __declspec(dllexport) bool F4SEPlugin_Load(const F4SE::LoadInterface* a_f4se)
{
        LOG("HMD_F4SE load");

        Settings::Load();          // Data/F4SE/HMD_F4SE.ini
        hud::RegisterScaleform();  // fscommand-функции для SWF
        papyrus::Register();       // нативные функции для HMD_F4SE.psc
        lean::InstallInputSink();  // Q/E

        F4SE::GetTaskInterface()->AddTask(PerFrameTick);       // [verify]
        LOG("HMD_F4SE loaded OK");
        return true;
}
