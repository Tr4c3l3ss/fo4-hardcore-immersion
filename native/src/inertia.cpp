#include "pch.h"
#include "inertia.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
// <tuple>/<utility> — для std::tie/std::make_pair (Spring-пружина ниже)
#include <tuple>
#include <utility>

namespace hmd::inertia {
        namespace {
                constexpr float PI = 3.14159265f;

                float g_springYaw = 0.f, g_springVelYaw = 0.f;
                float g_springPitch = 0.f, g_springVelPitch = 0.f;

                float g_prevCamYaw = 0.f, g_prevCamPitch = 0.f;
                bool  g_hasPrev = false;
                bool  g_applied = false;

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
                if (!Settings::g.enabled || !Settings::g.inertiaEnabled) return;
                if (!hal::InFirstPerson() || !hal::PlayerAliveAndPlaying()) {
                        if (g_applied) { ResetState(); }
                        return;
                }

                const float dt = FrameDelta();

                hal::Pose pose;
                if (!hal::ReadCameraPose(pose)) return;

                float velYaw = 0.f, velPitch = 0.f;
                if (g_hasPrev) {
                        velYaw = WrapAngle(pose.yaw - g_prevCamYaw) / dt;
                        velPitch = WrapAngle(pose.pitch - g_prevCamPitch) / dt;
                }
                g_prevCamYaw = pose.yaw;
                g_prevCamPitch = pose.pitch;
                g_hasPrev = true;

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

                auto node = hal::FindFPWeaponNode(Settings::g.fpWeaponNode.c_str());
                if (!node) return;

                static RE::NiMatrix3 baseRot{};
                if (!g_applied) {
                        baseRot = node->local.rotate;
                }
                RE::NiMatrix3 R = baseRot;
                // entry[i] — NiPoint4: доступ только через .pt[j] — operator[] у
                // NiPoint4 НЕТ (см. RE/NetImmerse/NiPoint4.h). Диагональ матрицы
                // смещаем — лёгкий «отскок» ствола за поворотом камеры.
                R.entry[0].pt[0] += -g_springYaw;
                R.entry[2].pt[2] += -g_springPitch;
                node->local.rotate = R;
                g_applied = true;
        }
}
