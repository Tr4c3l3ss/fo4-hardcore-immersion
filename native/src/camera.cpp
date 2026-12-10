// ============================================================================
// camera.cpp — BodyCAM-связка.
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

                float WrapAngle(float a)
                {
                        while (a > PI) a -= 2.f * PI;
                        while (a <= -PI) a += 2.f * PI;
                        return a;
                }

                float ExponentialLerp(float cur, float target, float rate, float dt)
                {
                        const float t = 1.f - std::exp(-rate * dt);
                        return cur + (target - cur) * t;
                }

                RE::NiPointer<RE::NiAVObject> g_weaponNode;
                bool  g_nodeLookupFailed = false;

                float g_lagYaw = 0.f;
                float g_lagPitch = 0.f;

                float FrameDelta()
                {
                        using clock = std::chrono::steady_clock;
                        static clock::time_point last = clock::now();
                        const auto now = clock::now();
                        float dt = std::chrono::duration<float>(now - last).count();
                        last = now;
                        return std::clamp(dt, 1.f / 240.f, 1.f / 15.f);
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

                if (!hal::InFirstPerson()) {
                        if (g_lagYaw != 0.f || g_lagPitch != 0.f) {
                                g_lagYaw = ExponentialLerp(g_lagYaw, 0.f, Settings::g.bcLerpRate * 2.f, dt);
                                g_lagPitch = ExponentialLerp(g_lagPitch, 0.f, Settings::g.bcLerpRate * 2.f, dt);
                        }
                        return;
                }

                if ((!g_weaponNode || !g_weaponNode.get()) && !g_nodeLookupFailed) {
                        g_weaponNode = hal::FindFPWeaponNode(Settings::g.fpWeaponNode.c_str());
                        if (!g_weaponNode) {
                                g_nodeLookupFailed = true;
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
                        g_lagYaw = ExponentialLerp(g_lagYaw, 0.f, Settings::g.bcLerpRate, dt);
                        g_lagPitch = ExponentialLerp(g_lagPitch, 0.f, Settings::g.bcLerpRate, dt);
                }

                pose.yaw = WrapAngle(pose.yaw + g_lagYaw);
                pose.pitch = std::clamp(pose.pitch + g_lagPitch, -PI / 2.f + 0.05f, PI / 2.f - 0.05f);
                pose.pos.z += Settings::g.headOffsetZ;

                hal::WriteCameraPose(pose);
        }
}
