// ============================================================================
// papyrus.cpp — регистрация нативных функций Papyrus (класс HMD_F4SE).
// Соответствие скрипту scripts/HMD_F4SE.psc:
//   int    GetVersion()
//   void   ReloadSettings()
//   void   SetHudState(bool inPA, int paModel, float hp01, float fatigue01)
//   void   SetLeanEnabled(bool enable)
//   void   ResetCameraState()   — вызывать из OnPlayerLoadGame
// ============================================================================
#include "papyrus.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "lean.h"
#include "camera.h"
#include "inertia.h"
#include "log.h"

namespace hmd::papyrus {
        namespace {
                constexpr int kVersion = 1;

                int32_t GetVersion(RE::StaticFunctionTag*)                 // [verify] StaticFunctionTag
                {
                        return kVersion;
                }

                void ReloadSettings(RE::StaticFunctionTag*)
                {
                        Settings::Reload();
                }

                void SetHudState(RE::StaticFunctionTag*, bool a_inPA, int32_t a_model, float a_hp, float a_fatigue)
                {
                        state::hudInPA.store(a_inPA);
                        state::hudPaModel.store(a_model);
                        state::hudHp01.store(std::clamp(a_hp, 0.f, 1.f));
                        state::hudFatigue01.store(std::clamp(a_fatigue, 0.f, 1.f));
                        state::hudDirty.store(true);
                }

                void SetLeanEnabled(RE::StaticFunctionTag*, bool a_enable)
                {
                        lean::SetEnabled(a_enable);
                }

                void ResetCameraState(RE::StaticFunctionTag*)
                {
                        camera::ResetState();
                        lean::ResetState();
                        inertia::ResetState();
                }
        }

        void Register()
        {
                // [verify] Стандартный путь CommonLibF4:
                auto* pi = F4SE::GetPapyrusInterface();                  // [verify]
                if (!pi) {
                        LOG_WARN("papyrus interface unavailable");
                        return;
                }
                pi->Register([](RE::BSScript::IVirtualMachine* vm) {     // [verify]
                        vm->RegisterFunction("GetVersion", "HMD_F4SE", GetVersion);
                        vm->RegisterFunction("ReloadSettings", "HMD_F4SE", ReloadSettings);
                        vm->RegisterFunction("SetHudState", "HMD_F4SE", SetHudState);
                        vm->RegisterFunction("SetLeanEnabled", "HMD_F4SE", SetLeanEnabled);
                        vm->RegisterFunction("ResetCameraState", "HMD_F4SE", ResetCameraState);
                        LOG("papyrus natives registered");
                        return true;
                });
        }
}
