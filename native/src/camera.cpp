// ============================================================================
// camera.cpp — BodyCAM-связка.
//
// Механика (как в игре BodyCAM и одноимённом референс-моде):
//   1. Берём мировое направление ствола FP-оружия (yaw/pitch).
//   2. Считаем дельту «оружие — камера».
//   3. Пока |дельта| < порога — камера не двигается (оружие «гуляет» свободно).
//   4. Превышение * followFactor = целевой доворот камеры; доворот догоняет
//      цель экспоненциальным lerp (rate из ini) — камера «плывёт» за оружием,
//      не прыгает.
//
// Дополнительно: fHeadOffsetZ — подъём камеры к уровню глаз ( камера на
// голове, а не на торсе), применяется поверх ванильной позы.
//
// Потокобезопасность: только локальные переменные + чтение ini-константы.
// Производительность: 1 поиск ноды кэшируется, ~10 операций с плавающей
// точкой на кадр — дешевле любого скриптового решения.
// ============================================================================
#include "camera.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::camera {
        namespace {
                constexpr float PI = 3.14159265f;

                float WrapAngle(float a) // в (-PI, PI]
                {
                        while (a > PI) a -= 2.f * PI;
                        while (a <= -PI) a += 2.f * PI;
                        return a;
                }

                float ExponentialLerp(float cur, float target, float rate, float dt)
                {
                        // dt-независимое сглаживание: cur -> target со скоростью rate (1/сек)
                        const float t = 1.f - std::exp(-rate * dt);
                        return cur + (target - cur) * t;
                }

                NiPointer<RE::NiAVObject> g_weaponNode;
                bool  g_nodeLookupFailed = false; // не спамить поиском каждый кадр при провале

                float g_lagYaw = 0.f;   // текущий доворот камеры за оружием
                float g_lagPitch = 0.f;

                // Таймер кадра (QPC) — dt для lerp
                float FrameDelta()
                {
                        using clock = std::chrono::steady_clock;
                        static clock::time_point last = clock::now();
                        const auto now = clock::now();
                        float dt = std::chrono::duration<float>(now - last).count();
                        last = now;
                        return std::clamp(dt, 1.f / 240.f, 1.f / 15.f); // защита от пауз/лагспайков
                }

                bool GetWeaponYawPitchSafe(float& yaw, float& pitch)
                {
                        return g_weaponNode && hal::GetWeaponYawPitch(g_weaponNode.get(), yaw, pitch);
                }
        }

        void ResetState()
        {
                g_lagYaw = 0.f;
                g_lagPitch = 0.f;
                g_weaponNode = nullptr;
                g_nodeLookupFailed = false;
        }

        void Tick()
        {
                if (!Settings::g.enabled || !Settings::g.bodycamEnabled) {
                        return;
                }
                if (!hal::PlayerAliveAndPlaying()) {
                        return;
                }

                const float dt = FrameDelta();

                // Не в FP — гасим накопленный доворот, чтобы при возврате не дёрнуло.
                if (!hal::InFirstPerson()) {
                        if (g_lagYaw != 0.f || g_lagPitch != 0.f) {
                                g_lagYaw = ExponentialLerp(g_lagYaw, 0.f, Settings::g.bcLerpRate * 2.f, dt);
                                g_lagPitch = ExponentialLerp(g_lagPitch, 0.f, Settings::g.bcLerpRate * 2.f, dt);
                        }
                        return;
                }

                // Кэш ноды оружия: ищем один раз, при смене модели FP-модель
                // пересоздаётся — если нода умерла, ищем заново.
                if ((!g_weaponNode || !g_weaponNode.get()) && !g_nodeLookupFailed) {
                        g_weaponNode = hal::FindFPWeaponNode(Settings::g.fpWeaponNode.c_str());
                        if (!g_weaponNode) {
                                g_nodeLookupFailed = true; // повтор через ResetState из Papyrus
                                LOG_WARN("FP weapon node '%s' не найдена", Settings::g.fpWeaponNode.c_str());
                        }
                }

                float wYaw = 0.f, wPitch = 0.f;
                const bool haveWeapon = GetWeaponYawPitchSafe(wYaw, wPitch);

                hal::Pose pose;
                if (!hal::ReadCameraPose(pose)) {
                        return;
                }

                if (haveWeapon) {
                        const float thresh = Settings::g.bcThresholdDeg * PI / 180.f;

                        // Дельта «оружие — камера» по каждому углу.
                        const float dYaw = WrapAngle(wYaw - pose.yaw);
                        const float dPitch = WrapAngle(wPitch - pose.pitch);

                        const float excessYaw = std::fabs(dYaw) > thresh
                                ? (dYaw - std::copysign(thresh, dYaw)) * Settings::g.bcFollowFactor : 0.f;
                        const float excessPitch = std::fabs(dPitch) > thresh
                                ? (dPitch - std::copysign(thresh, dPitch)) * Settings::g.bcFollowFactor : 0.f;

                        g_lagYaw = ExponentialLerp(g_lagYaw, excessYaw, Settings::g.bcLerpRate, dt);
                        g_lagPitch = ExponentialLerp(g_lagPitch, excessPitch, Settings::g.bcLerpRate, dt);
                }
                else {
                        // Оружие убрано — плавно возвращаем камеру в исходное.
                        g_lagYaw = ExponentialLerp(g_lagYaw, 0.f, Settings::g.bcLerpRate, dt);
                        g_lagPitch = ExponentialLerp(g_lagPitch, 0.f, Settings::g.bcLerpRate, dt);
                }

                // Применяем: доворот поверх ванильной позы + подъём к глазам.
                pose.yaw = WrapAngle(pose.yaw + g_lagYaw);
                pose.pitch = std::clamp(pose.pitch + g_lagPitch, -PI / 2.f + 0.05f, PI / 2.f - 0.05f);
                pose.pos.z += Settings::g.headOffsetZ;

                hal::WriteCameraPose(pose);
        }
}
