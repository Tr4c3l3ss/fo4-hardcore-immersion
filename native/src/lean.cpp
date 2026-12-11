// lean.cpp — визуальные наклоны Q/E (камера, БЕЗ движения капсулы).
//
// Ввод: в CommonLibF4 (community) у BSInputDeviceManager НЕТ AddEventSink
// (проверено поиском по всем заголовкам репозитория), а у ButtonEvent нет
// IsPressed()/AsButtonEvent(). Поэтому клавиши опрашиваются напрямую через
// GetAsyncKeyState — стандартный паттерн F4SE-плагинов для polled-хоткеев.
// Опрос идёт из пер-кадрового таска на игровом потоке (Tick ниже), 2 вызова
// на кадр — дешевле любой диспетчеризации.
//
// Защита от ложных срабатываний:
//   * GetActiveWindow() != nullptr — окно игры в фокусе (не alt-tab);
//   * LeanAllowed() блокирует наклон при открытых диалоге/консоли/меню.
//
// Физика наклона не тронута: смещение позы камеры вбок вдоль right-вектора,
// опциональный присед; капсула игрока не двигается — ноль проблем с физикой,
// хитбоксами и Survival-механиками. Направление (Q влево / E вправо) сверить
// в игре; при инверсии поменять местами знаки target (см. docs/testing-plan.md).
#include "pch.h"
#include "lean.h"
#include "settings.h"
#include "state.h"
#include "hal_fo4.h"
#include "log.h"

namespace hmd::lean {
        namespace {
                constexpr float PI = 3.14159265f;
                // Win32 virtual-key коды Q/E (не DIK-сканкоды)
                constexpr int VK_Q = 0x51;
                constexpr int VK_E = 0x45;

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

                // Зажата ли клавиша: высокий бит GetAsyncKeyState = физически зажата.
                // GetActiveWindow() — окно, принадлежащее очереди сообщений нашего
                // (игрового) потока; nullptr, если окно игры не активно — тогда
                // наклон не триггерим, чтобы не дёргать камеру из другого приложения.
                bool KeyHeld(int a_vk)
                {
                        if (!GetActiveWindow()) {
                                return false;
                        }
                        return (GetAsyncKeyState(a_vk) & 0x8000) != 0;
                }

                bool LeanAllowed()
                {
                        auto* ui = RE::UI::GetSingleton();
                        if (!ui || ui->GetMenuOpen("DialogueMenu"sv) || ui->GetMenuOpen("Console"sv)) {
                                return false;
                        }
                        return hal::PlayerAliveAndPlaying();
                }
        }

        void InstallInputSink()
        {
                // Имя сохранено для совместимости вызова из main.cpp. Sink-регистрации
                // в CommonLibF4 (community) не существует — работает пер-кадровый
                // опрос KeyHeld() внутри Tick().
                LOG("lean input: GetAsyncKeyState poll (no sink API in CommonLibF4 community)");
        }

        void SetEnabled(bool a_enable)
        {
                g_enabled = a_enable;
                if (!a_enable) g_cur = 0.f;
        }

        void ResetState()
        {
                g_cur = 0.f;
        }

        void Tick()
        {
                if (!Settings::g.enabled || !Settings::g.leanEnabled || !g_enabled) return;

                const float dt = FrameDelta();

                const float target = KeyHeld(VK_Q) ? -1.f : (KeyHeld(VK_E) ? 1.f : 0.f);
                if (target != 0.f && !LeanAllowed()) return;

                g_cur = ExponentialLerp(g_cur, target, Settings::g.leanSpeed, dt);
                if (std::fabs(g_cur) < 0.004f && target == 0.f) {
                        if (g_cur != 0.f) { g_cur = 0.f; }
                        else { return; }
                }

                hal::Pose pose;
                if (!hal::ReadCameraPose(pose)) return;

                // right-вектор камеры в плоскости XY из yaw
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
