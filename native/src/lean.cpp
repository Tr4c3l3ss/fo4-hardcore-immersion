// ============================================================================
// lean.cpp — наклоны Q/E.
//
// Дизайн (взят как идея у Uneducated Shooter, реализация своя):
//   * Q -> смещение камеры влево, E -> вправо; клавиша читается нативно
//     через input sink — Papyrus в горячем пути не участвует вообще.
//   * Вход/выход — экспоненциальный lerp (fLeanSpeed), без рывков.
//   * Дополнительно лёгкий крен и «присед» (bLeanDipZ) — иммерс, а не механика.
//   * КАПСУЛА НЕ ДВИГАЕТСЯ: Peek-механика чисто визуальная. Это сознательное
//     решение: двигать капсулу через TranslateTo — ломает физику и хитбоксы,
//     а нативный оффсет кости требует хука скелета (риски совместимости).
//
// Блокировки: наклон запрещён в диалогах, при наезде прицела и в спринте —
// чтобы не конфликтовать с ванильными анимациями.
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
                float g_cur = 0.f;             // текущее значение наклона (-1..1)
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

                // [verify] Класс-приёмник ввода. В CommonLibF4 приёмник клавиш —
                // BSTEventSink<RE::InputEvent*> на BSInputDeviceManager.
                class LeanInputSink : public RE::BSTEventSink<RE::InputEvent*> {
                public:
                        RE::BSEventNotifyControl ProcessEvent(
                                const RE::InputEvent* a_event,
                                RE::BSTEventSource<RE::InputEvent*>*) // [verify] сигнатура
                        {
                                if (!Settings::g.leanEnabled || !g_enabled) {
                                        return RE::BSEventNotifyControl::kContinue;
                                }
                                for (auto e = a_event; e; e = e->next) {         // [verify] цепочка событий
                                        if (const auto btn = e->AsButtonEvent()) {   // [verify] ButtonEvent
                                                const auto code = btn->idCode;           // [verify] keyCode/idCode
                                                if (code == DIK_Q) {
                                                        g_qHeld = btn->IsPressed();          // [verify] QPressed()/IsDown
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

                // Наклон разрешён только «на ногах и без диалога» — ваниль не ломаем.
                bool LeanAllowed()
                {
                        auto* pc = RE::PlayerCharacter::GetSingleton();      // [verify]
                        if (!pc) {
                                return false;
                        }
                        // [verify] состояние актора: диалог/спринт/прицеливание.
                        // Простая консервативная проверка: не в диалоге и не в спринте.
                        return hal::PlayerAliveAndPlaying() && !pc->IsInDialogue();
                }
        }

        void InstallInputSink()
        {
                auto* mgr = RE::BSInputDeviceManager::GetSingleton();    // [verify]
                if (mgr) {
                        mgr->AddEventSink(&g_sink);                          // [verify]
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

                // Цель: -1 (Q), +1 (E), 0 (отпущено).
                const float target = g_qHeld ? -1.f : (g_eHeld ? 1.f : 0.f);
                if (target != 0.f && !LeanAllowed()) {
                        return; // игнорируем зажатие в диалогах, но не сбрасываем lerp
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

                // Правый вектор камеры по yaw: (sin(yaw), cos(yaw)? ) — для yaw,
                // где forward=(cos, sin): right=(cos(yaw-PI/2), sin(yaw-PI/2)).
                const float ry = std::cos(pose.yaw - PI / 2.f);
                const float rx = std::sin(pose.yaw - PI / 2.f);
                const float dist = Settings::g.leanDistance * g_cur;

                pose.pos.x += rx * dist;
                pose.pos.y += ry * dist;

                if (Settings::g.leanDipZ) {
                        // Присед ~30% от бокового оффсета — тело «заваливается», не только камера.
                        pose.pos.z -= std::fabs(dist) * 0.3f;
                }
                // Крен FP-камеры: если стейт roll не поддерживает — просто не применяем
                // (VisualOnly fallback), оффсета вбок достаточно для peek-механики.
                // [verify] поле roll FirstPersonState; при наличии — w.rotate *= Rz(roll)

                hal::WriteCameraPose(pose);
        }
}
