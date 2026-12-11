// ============================================================================
// hal_fo4.h — единственный слой прямого контакта с движком.
// Если CI-сборка ругается на имена API — править только hal_fo4.cpp.
// Вся математика в camera/lean/inertia не знает о реализации движка.
// В CommonLibF4 (community) нет глобального алиаса NiPointer — только
// RE::NiPointer (RE/NetImmerse/NiSmartPointer.h), поэтому квалифицируем.
// ============================================================================
#pragma once
#include "pch.h"

namespace hmd::hal {
        // Поза камеры от первого лица (yaw/pitch в радианах, мировые)
        struct Pose {
                RE::NiPoint3 pos{ 0.f, 0.f, 0.f };
                float yaw = 0.f;    // вокруг Z
                float pitch = 0.f;  // вверх/вниз
        };

        bool        InFirstPerson();               // игрок в FP-виде?
        bool        PlayerAliveAndPlaying();       // не в меню/не мёртв
        RE::NiPointer<RE::NiAVObject> FindFPWeaponNode(const char* a_name); // нода оружия FP
        bool        GetWeaponYawPitch(RE::NiAVObject* a_node, float& yaw, float& pitch);
        bool        ReadCameraPose(Pose& a_out);   // текущая поза FP-камеры
        void        WriteCameraPose(const Pose& a_pose); // запись позы поверх ванили
        float       CarriedWeight();               // вес инвентаря игрока (для v2-инерции взгляда)

        // HUD: протолкнуть состояние в HUDMenu.swf (Invoke("HMD_OnState", ...)).
        // Молча вернёт false, если HUD не пропатчен/меню нет — без спама в лог.
        bool        PushHudState(bool a_inPA, int a_paModel, float a_hp01, float a_fatigue01);
}
