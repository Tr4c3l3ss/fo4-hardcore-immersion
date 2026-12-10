// ============================================================================
//  HMD_F4SE — нативный слой мода Hardcore Immersion Suite (Fallout 4 NG)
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
                F4SE::GetTaskInterface()->AddTask(PerFrameTick);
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
        const auto rt = a_f4se->RuntimeVersion();
        LOG("runtime %s", rt.String().c_str());
        if (rt < REL::Version{ 1, 10, 980, 0 }) {
                LOG("ERROR: требуется Next-Gen (>= 1.10.980)");
                return nullptr;
        }
        return a_f4se;
}

extern "C" __declspec(dllexport) bool F4SEPlugin_Load(const F4SE::LoadInterface* a_f4se)
{
        LOG("HMD_F4SE load");

        Settings::Load();
        hud::RegisterScaleform();
        papyrus::Register();
        lean::InstallInputSink();

        F4SE::GetTaskInterface()->AddTask(PerFrameTick);
        LOG("HMD_F4SE loaded OK");
        return true;
}
