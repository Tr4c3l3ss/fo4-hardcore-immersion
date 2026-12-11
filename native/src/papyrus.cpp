// papyrus.cpp — регистрация нативных функций Papyrus (класс HMD_F4SE).
// Соответствие скрипту scripts/HMD_F4SE.psc (все функции Global Native):
//   int    GetVersion()
//   void   ReloadSettings()
//   void   SetHudState(bool inPA, int paModel, float hp01, float fatigue01)
//   void   SetLeanEnabled(bool enable)
//   void   ResetCameraState()   — вызывать из OnPlayerLoadGame
//
// CommonLibF4 (community): у IVirtualMachine НЕТ RegisterFunction — нативы
// привязываются через BindNativeMethod(object, function, func) (см.
// RE/Bethesda/BSScriptUtil.h; живой пример — F4SEStub/runtime/src/Papyrus/Common.h).
// self-параметр глобальных функций — std::monostate: NativeFunction требует
// valid_self, и для global-функций это именно monostate (StaticFunctionTag*
// в этой ветке не участвует). Papyrus Int -> std::int32_t, Float -> float.
#include "pch.h"
#include "papyrus.h"
#include "settings.h"
#include "state.h"
#include "lean.h"
#include "camera.h"
#include "inertia.h"
#include "log.h"

namespace hmd::papyrus {
        namespace {
                constexpr std::int32_t kVersion = 1;

                // --- Глобальные нативы: self-слот = std::monostate -------------

                std::int32_t GetVersion(std::monostate)
                {
                        return kVersion;
                }

                void ReloadSettings(std::monostate)
                {
                        Settings::Reload();   // перечитать Data/F4SE/HMD_F4SE.ini на лету
                }

                void SetHudState(std::monostate, bool a_inPA, std::int32_t a_model, float a_hp, float a_fatigue)
                {
                        state::hudInPA.store(a_inPA);
                        state::hudPaModel.store(a_model);
                        state::hudHp01.store(std::clamp(a_hp, 0.f, 1.f));
                        state::hudFatigue01.store(std::clamp(a_fatigue, 0.f, 1.f));
                        state::hudDirty.store(true);
                }

                void SetLeanEnabled(std::monostate, bool a_enable)
                {
                        lean::SetEnabled(a_enable);
                }

                void ResetCameraState(std::monostate)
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
                // RegisterFunctions = bool F4SEAPI(RE::BSScript::IVirtualMachine*) —
                // лямбда без захвата неявно конвертируется в указатель на функцию.
                const bool ok = pi->Register([](RE::BSScript::IVirtualMachine* vm) {
                        if (!vm) {
                                return false;
                        }
                        vm->BindNativeMethod("HMD_F4SE"sv, "GetVersion"sv, &GetVersion);
                        vm->BindNativeMethod("HMD_F4SE"sv, "ReloadSettings"sv, &ReloadSettings);
                        vm->BindNativeMethod("HMD_F4SE"sv, "SetHudState"sv, &SetHudState);
                        vm->BindNativeMethod("HMD_F4SE"sv, "SetLeanEnabled"sv, &SetLeanEnabled);
                        vm->BindNativeMethod("HMD_F4SE"sv, "ResetCameraState"sv, &ResetCameraState);
                        LOG("papyrus natives registered (BindNativeMethod)");
                        return true;
                });
                if (!ok) {
                        LOG_WARN("papyrus Register failed");
                }
        }
}
