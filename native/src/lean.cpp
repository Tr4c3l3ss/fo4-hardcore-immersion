// ============================================================================
// lean.cpp — наклоны Q/E.
// ============================================================================
#include "lean.h"
#include "pch.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::lean {
        namespace {
                constexpr float PI = 3.14159265f;
                constexpr int DIK_Q = 0x10;
                constexpr int DIK_E = 0x12;

                bool  g_qHeld = false;
                bool  g_eHeld = false;
                float g_cur = 0.f;
                bool  g_enabled = true;

                float ExponentialLerp(float cur, float target, float rate, float dt)
                {
                        const float t = 1.f - std::exp(-rate * dt);
                        return cur + (target - cur) * t;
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

                class LeanInputSink : public RE::BSTEventSink<RE::InputEvent*> {
                public:
                        RE::BSEventNotifyControl ProcessEvent(
                                RE::InputEvent* const& a_event,
                                RE::BSTEventSource<RE::InputEvent*>*) override
                        {
                                if (!Settings::g.leanEnabled || !g_enabled) {
                                        return RE::BSEventNotifyControl::kContinue;
                                }
                                for (auto e = a_event; e; e = e->next) {
                                        if (e->GetEventType() == RE::INPUT_EVENT_TYPE::kButton) {
                                                auto* btn = static_cast<RE::ButtonEvent*>(e);
                                                const auto code = btn->idCode;
                                                if (code == DIK_Q) {
                                                        g_qHeld = btn->IsPressed();
                                                }
                                                else if (code == DIK_E) {
                                                        g_eHeld = btn->IsPressed();
                                                }
                                        }
                                }
                                return RE::BSEventNotifyControl::kContinue;
                        }
                };

                LeanInputSink g_sink;

                bool LeanAllowed()
                {
                        auto* pc = RE::PlayerCharacter::GetSingleton();
                        if (!pc) {
                                return false;
                        }
                        return hal::PlayerAliveAndPlaying() &&
                               !RE::UI::GetSingleton()->IsMenuOpen("DialogueMenu"sv);
                }
        }

        void InstallInputSink()
        {
                auto* mgr = RE::BSInputDeviceManager::GetSingleton();
                if (mgr) {
                        mgr->AddEventSink(&g_sink);
                        LOG("lean input sink installed");
                }
        }

        void SetEnabled(bool a_enable)
        {
                g_enabled = a_enable;
                if (!a_enable) {
                        g_qHeld = g_eHeld = false;
                }
        }

        void ResetState()
        {
                g_qHeld = g_eHeld = false;
                g_cur = 0.f;
        }

        void Tick()
        {
                if (!Settings::g.enabled || !Settings::g.leanEnabled || !g_enabled) {
                        return;
                }
                const float dt = FrameDelta();

                const float target = g_qHeld ? -1.f : (g_eHeld ? 1.f : 0.f);
                if (target != 0.f && !LeanAllowed()) {
                        return;
                }

                g_cur = ExponentialLerp(g_cur, target, Settings::g.leanSpeed, dt);
                if (std::fabs(g_cur) < 0.004f && target == 0.f) {
                        if (g_cur != 0.f) { g_cur = 0.f; }
                        else { return; }
                }

                hal::Pose pose;
                if (!hal::ReadCameraPose(pose)) {
                        return;
                }

                const float ry = std::cos(pose.yaw - PI / 2.f);
                const float rx = std::sin(pose.yaw - PI / 2.f);
                const float dist = Settings::g.leanDistance * g_cur;

                pose.pos.x += rx * dist;
                pose.pos.y += ry * dist;

                if (Settings::g.leanDipZ) {
                        pose.pos.z -= std::fabs(dist) * 0.3f;
                }

                hal::WriteCameraPose(pose);
        }
}
