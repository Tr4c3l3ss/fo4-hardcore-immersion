// settings.h — конфиг Data/F4SE/HMD_F4SE.ini. Все твики в одном месте,
// ReloadSettings() из Papyrus перечитывает на лету (без перезапуска игры).
#pragma once
#include "pch.h"

namespace hmd::Settings {
        struct Data {
                // [General]
                bool   enabled = true;

                // [Camera] — BodyCAM
                bool   bodycamEnabled = true;
                float  bcThresholdDeg = 12.0f;    // угол оружия, с которого камера доворачивает
                float  bcFollowFactor = 0.55f;    // доля превышения порога, отдаваемая камере (0..1)
                float  bcLerpRate     = 9.0f;     // скорость догоняния (1/сек)
                float  headOffsetZ    = 0.0f;     // подъём камеры (юниты; ~6-8 = уровень глаз)
                std::string fpWeaponNode = "WeaponNode"; // имя ноды оружия в FP-скелете

                // [Lean]
                bool   leanEnabled  = true;
                float  leanDistance = 22.0f;      // боковой оффсет камеры (юниты)
                float  leanRollDeg  = 4.0f;       // крен (если FP-стейт поддерживает roll)
                float  leanSpeed    = 10.0f;      // скорость входа/выхода
                bool   leanDipZ     = true;       // лёгкий присед при наклоне (иммерс)

                // [Inertia] — FP-оружие (по мотивам FP Gunplay / Inertia)
                bool   inertiaEnabled = true;
                float  inertiaGain    = 1.6f;     // реакция оружия на поворот игрока
                float  inertiaStiff   = 140.0f;   // жёсткость пружины
                float  inertiaDamp    = 16.0f;    // демпфирование
                float  inertiaMaxDeg  = 7.0f;     // предел отклонения оружия

                // [Hud]
                bool   hudPush = true;            // слать состояние в HUDMenu (если SWF пропатчен)
        };

        extern Data g;

        void Load();      // первичное чтение ini
        void Reload();    // по вызову из Papyrus (HMD_F4SE.ReloadSettings())
        const char* IniPath();
}
