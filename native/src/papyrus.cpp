// ============================================================================
// papyrus.cpp — регистрация нативных функций Papyrus (класс HMD_F4SE).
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

                int32_t GetVersion(RE::BSScript::StaticFunctionTag*)
                {
                        return kVersion;
                }

                void ReloadSettings(RE::BSScript::StaticFunctionTag*)
                {
                        Settings::Reload();
                }

                void SetHudState(RE::BSScript::StaticFunctionTag*, bool a_inPA, int32_t a_model, float a_hp, float a_fatigue)
                {
                        state::hudInPA.store(a_inPA);
                        state::hudPaModel.store(a_model);
                        state::hudHp01.store(std::clamp(a_hp, 0.f, 1.f));
                        state::hudFatigue01.store(std::clamp(a_fatigue, 0.f, 1.f));
                        state::hudDirty.store(true);
                }

                void SetLeanEnabled(RE::BSScript::StaticFunctionTag*, bool a_enable)
                {
                        lean::SetEnabled(a_enable);
                }

                void ResetCameraState(RE::BSScript::StaticFunctionTag*)
                {
                        camera::ResetState();
                        lean::ResetState();
                        inertia::ResetState();
                }
        }

        void Register()
        {
                auto* pi = F4SE::GetPapyrusInterface();
                if (!pi) {
                        LOG_WARN("papyrus interface unavailable");
                        return;
                }
                pi->Register([](RE::BSScript::IVirtualMachine* vm) {
                        vm->RegisterFunction("GetVersion"sv, "HMD_F4SE"sv, GetVersion);
                        vm->RegisterFunction("ReloadSettings"sv, "HMD_F4SE"sv, ReloadSettings);
                        vm->RegisterFunction("SetHudState"sv, "HMD_F4SE"sv, SetHudState);
                        vm->RegisterFunction("SetLeanEnabled"sv, "HMD_F4SE"sv, SetLeanEnabled);
                        vm->RegisterFunction("ResetCameraState"sv, "HMD_F4SE"sv, ResetCameraState);
                        LOG("papyrus natives registered");
                        return true;
                });
        }
}
