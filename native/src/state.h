// state.h — разделяемое состояние между потоками (Papyrus -> render thread).
// Только атомики: Papyrus VM и render thread не должны шарить мьютексы.
#pragma once
#include "pch.h"

namespace hmd::state {
        // Жив ли игрок и в игре (ставится из Papyrus OnInit / OnPlayerLoadGame)
        inline std::atomic<bool> playerActive{ false };

        // Состояние HUD, заполняется из Papyrus (HMD_PlayerHUD.psc):
        // inPA      — игрок в силовой броне
        // paModel   — индекс модели ПБ по FormList'у keyword'ов (0 = неизвестна)
        // hp01      — здоровье 0..1
        // fatigue01 — усталость 0..1 (SleepNeed в Survival, иначе 0)
        inline std::atomic<bool>    hudInPA{ false };
        inline std::atomic<int>     hudPaModel{ 0 };
        inline std::atomic<float>   hudHp01{ 1.0f };
        inline std::atomic<float>   hudFatigue01{ 0.0f };
        inline std::atomic<bool>    hudDirty{ false };

        // Lean-вход от input sink (−1 = Q влево, +1 = E вправо, 0 = нет)
        inline std::atomic<float> leanTarget{ 0.0f };
}
