// main.cpp — входные точки F4SE-плагина (сигнатуры сверены с
// ExampleProject/src/main.cpp ветки community CommonLibF4):
//   F4SEPlugin_Query  -> bool (НЕ PluginInfo*)
//   F4SEPlugin_Load   -> bool, обязан первым вызывать F4SE::Init(a_f4se),
//                        иначе GetTaskInterface() и прочие интерфейсы пусты.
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
        // Самоперерегистрирующаяся задача на игровой поток.
        // Один таск на все нативные модули — ноль вызовов Papyrus в горячем пути.
        void PerFrameTick()
        {
                if (state::playerActive.load(std::memory_order_relaxed)) {
                        camera::Tick();
                        lean::Tick();
                        inertia::Tick();
                }
                if (state::hudDirty.exchange(false)) {
                        // Scaleform::Invoke допустим только в UI-потоке — через AddUITask
                        F4SE::GetTaskInterface()->AddUITask([]() { hud::PushToHud(); });
                }
                F4SE::GetTaskInterface()->AddTask(PerFrameTick);
        }
}

extern "C" __declspec(dllexport) bool F4SEPlugin_Query(
        const F4SE::QueryInterface* a_f4se,
        F4SE::PluginInfo*           a_info)
{
        a_info->infoVersion = F4SE::PluginInfo::kVersion;
        a_info->name        = "HMD_F4SE";
        a_info->version     = 1;

        if (a_f4se->IsEditor()) {
                LOG("ERROR: загружен в редакторе — отказ");
                return false;
        }
        const auto rt = a_f4se->RuntimeVersion();
        LOG("runtime %s", rt.string().c_str());
        // NG-сборка: 1.10.980 и новее. На old-gen честно отказываемся.
        if (rt < REL::Version{ 1, 10, 980, 0 }) {
                LOG("ERROR: требуется Next-Gen (>= 1.10.980)");
                return false;
        }
        return true;
}

extern "C" __declspec(dllexport) bool F4SEPlugin_Load(const F4SE::LoadInterface* a_f4se)
{
        // ОБЯЗАТЕЛЬНО: инициализирует Task/Papyrus/Scaleform-интерфейсы.
        F4SE::Init(a_f4se);
        LOG("HMD_F4SE load");

        Settings::Load();          // Data/F4SE/HMD_F4SE.ini
        hud::RegisterScaleform();  // fscommand-функции для SWF
        papyrus::Register();       // нативные функции для HMD_F4SE.psc
        lean::InstallInputSink();  // опрос клавиатуры (Q/E)

        F4SE::GetTaskInterface()->AddTask(PerFrameTick);
        LOG("HMD_F4SE loaded OK");
        return true;
}
