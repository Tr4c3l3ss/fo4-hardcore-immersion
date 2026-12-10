// ============================================================================
// inertia.cpp — инерция оружия от первого лица.
//
// Идея (как в FP Gunplay Overhaul / Inertia): при повороте взгляда оружие
// «отстаёт» — узнаваемая тяжёлая физика. Реализация: считаем угловую скорость
// поворота камеры, отклоняем ноду оружия пружиной (stiffness/damping),
// ограничиваем отклонение fInertiaMaxDeg. Работает ТОЛЬКО с локальной
// трансформацией ноды оружия — анимации и ванильный sway не трогаем.
// ============================================================================
#include "inertia.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"

namespace hmd::inertia {
        namespace {
                constexpr float PI = 3.14159265f;

                // Состояние пружины по yaw/pitch
                float g_springYaw = 0.f, g_springVelYaw = 0.f;
                float g_springPitch = 0.f, g_springVelPitch = 0.f;

                float g_prevCamYaw = 0.f, g_prevCamPitch = 0.f;
                bool  g_hasPrev = false;
                bool  g_applied = false; // применяли ли мы трансформацию на прошлом кадре

                float WrapAngle(float a)
                {
                        while (a > PI) a -= 2.f * PI;
                        while (a <= -PI) a += 2.f * PI;
                        return a;
                }

                float FrameDelta()
                {
                        using clock = std::chrono::steady_clock;
                        static clock::time_point last = clock::now();
                        const auto now = clock::now();
                        float dt = std::chrono::duration<float>(now - last).count();
                        last = now;
                        return std::clamp(dt, 1.f / 240.f, 1.f / 15.f);
                }
        }

        void ResetState()
        {
                g_springYaw = g_springVelYaw = 0.f;
                g_springPitch = g_springVelPitch = 0.f;
                g_hasPrev = false;
                g_applied = false;
        }

        void Tick()
        {
                if (!Settings::g.enabled || !Settings::g.inertiaEnabled) {
                        return;
                }
                if (!hal::InFirstPerson() || !hal::PlayerAliveAndPlaying()) {
                        if (g_applied) { ResetState(); }
                        return;
                }

                const float dt = FrameDelta();

                hal::Pose pose;
                if (!hal::ReadCameraPose(pose)) {
                        return;
                }

                // Угловая скорость поворота камеры (рад/с)
                float velYaw = 0.f, velPitch = 0.f;
                if (g_hasPrev) {
                        velYaw = WrapAngle(pose.yaw - g_prevCamYaw) / dt;
                        velPitch = WrapAngle(pose.pitch - g_prevCamPitch) / dt;
                }
                g_prevCamYaw = pose.yaw;
                g_prevCamPitch = pose.pitch;
                g_hasPrev = true;

                // Пружина: цель = отклонение против поворота (камера повернулась —
                // оружие на мгновение «осталось» на месте).
                const float maxDev = Settings::g.inertiaMaxDeg * PI / 180.f;
                const float targetYaw = std::clamp(-velYaw * Settings::g.inertiaGain * 0.05f, -maxDev, maxDev);
                const float targetPitch = std::clamp(velPitch * Settings::g.inertiaGain * 0.05f, -maxDev, maxDev);

                const auto Spring = [dt](float pos, float vel, float target, float stiff, float damp) {
                        const float accel = (target - pos) * stiff - vel * damp;
                        vel += accel * dt;
                        return std::make_pair(pos + vel * dt, vel);
                };
                std::tie(g_springYaw, g_springVelYaw) =
                        Spring(g_springYaw, g_springVelYaw, targetYaw, Settings::g.inertiaStiff, Settings::g.inertiaDamp);
                std::tie(g_springPitch, g_springVelPitch) =
                        Spring(g_springPitch, g_springVelPitch, targetPitch, Settings::g.inertiaStiff, Settings::g.inertiaDamp);

                // Применяем к ноде оружия как ДОПОЛНИТЕЛЬНОЕ смещение к локальному
                // повороту. Чтобы не конфликтовать с анимациями, храним ванильную
                // локальную трансформацию и поверх добавляем наш доворот.
                auto node = hal::FindFPWeaponNode(Settings::g.fpWeaponNode.c_str()); // [verify] кэш вынести в state
                if (!node) {
                        return;
                }
                // [verify] Ниже — прямая правка local rotate ноды. Референсные
                // FP-инерции делают так же; при первой CI-сборке проверяем состав
                // NiTransform в CommonLibF4.
                static RE::NiMatrix3 baseRot{};
                if (!g_applied) {
                        baseRot = node->local.rotate; // запомнили ванильный поворот
                }
                RE::NiMatrix3 R = baseRot;
                R.entry[0][0] += -g_springYaw; // [verify] упрощённое сложение поворотов
                R.entry[2][2] += -g_springPitch;
                node->local.rotate = R;
                g_applied = true;
        }
}
